import json, os, threading, time
from flask import Flask, jsonify, render_template
try:
 import serial
 from serial.tools import list_ports
except ImportError:
 serial=None
 list_ports=None
app=Flask(__name__)
latest={"connected":False,"state":"Waiting for Arduino"}
lock=threading.Lock()
def serial_reader():
 global latest
 if serial is None:
  with lock: latest={"connected":False,"state":"Install dashboard requirements"}
  return
 chosen=os.environ.get("ARDUINO_PORT","")
 while True:
  try:
   port=chosen or next((p.device for p in list_ports.comports()),None)
   if not port: time.sleep(3);continue
   with serial.Serial(port,int(os.environ.get("ARDUINO_BAUD","9600")),timeout=2) as ser:
    time.sleep(2)
    while True:
     line=ser.readline().decode(errors="ignore").strip()
     if line.startswith("{"):
      data=json.loads(line);data["connected"]=True
      with lock: latest=data
  except Exception as exc:
   with lock: latest={"connected":False,"state":"Serial reconnecting","error":str(exc)}
   time.sleep(3)
@app.get("/")
def home(): return render_template("index.html")
@app.get("/api/data")
def api_data():
 with lock: return jsonify(latest)
if __name__=="__main__":
 threading.Thread(target=serial_reader,daemon=True).start()
 app.run(host="127.0.0.1",port=5000,debug=False)