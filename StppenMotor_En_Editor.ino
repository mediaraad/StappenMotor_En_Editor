#include "secrets.h"
#include <WiFi.h>
#include <WebServer.h>
#include "motion_engine.h"
#include "motion_types.h"

// WiFi
const char* ssid = WIFI_TP_SSID;
const char* password = WIFI_TP_PASSWORD;

WebServer server(80);
MotionEngine motionEngine;

// Motor pins ULN2003
const int motorPins[] = {14, 12, 13, 15};
int stepIndex = 0;
unsigned long previousMicros = 0;

// 8-step half-step sequence
const int steps[8][4] = {
  {1,0,0,0},{1,1,0,0},{0,1,0,0},{0,1,1,0},
  {0,0,1,0},{0,0,1,1},{0,0,0,1},{1,0,0,1}
};

// ---------- HTML / Webeditor ----------
#include "motion_webeditor.h" // htmlPage

// ---------- Handlers ----------
void handleRoot() { server.send(200,"text/html",htmlPage); }

void handleSetBlock() {
  if(server.hasArg("index") && server.hasArg("field") && server.hasArg("value")){
    int idx = server.arg("index").toInt();
    String field = server.arg("field");
    String val = server.arg("value");
    MotionBlock* b = motionEngine.getBlock(idx);
    if(!b) return;

    if(field == "minSpeed") b->minSpeed = val.toInt();
    if(field == "maxSpeed") b->maxSpeed = val.toInt();
    if(field == "minDuration") b->minDuration = val.toInt();
    if(field == "maxDuration") b->maxDuration = val.toInt();
    if(field == "randomness") b->randomness = val.toFloat();
    if(field == "intensity") b->intensity = val.toInt();
    if(field == "type") b->type = val.toInt();
  }
  server.send(200,"text/plain","OK");
}

void handleAddBlock() { motionEngine.addBlock(MotionBlock()); server.send(200,"text/plain","OK"); }
void handleRemoveBlock() {
  if(server.hasArg("index")) motionEngine.removeBlock(server.arg("index").toInt());
  server.send(200,"text/plain","OK");
}

void handleSetDirection() {
  if(server.hasArg("value")) {
    bool dir = server.arg("value") == "true";
    // override direction for all blocks?
  }
  server.send(200,"text/plain","OK");
}

void handleSetSpeedScale() {
  if(server.hasArg("value")) motionEngine.setSpeedScale(server.arg("value").toFloat());
  server.send(200,"text/plain","OK");
}

void handleGetBlocks() {
  String json = "[";
  for(int i=0;i<motionEngine.getBlockCount();i++){
    MotionBlock* b = motionEngine.getBlock(i);
    json += "{";
    json += "\"type\":" + String(b->type) + ",";
    json += "\"minSpeed\":" + String(b->minSpeed) + ",";
    json += "\"maxSpeed\":" + String(b->maxSpeed) + ",";
    json += "\"minDuration\":" + String(b->minDuration) + ",";
    json += "\"maxDuration\":" + String(b->maxDuration) + ",";
    json += "\"randomness\":" + String(b->randomness,'2') + ",";
    json += "\"intensity\":" + String(b->intensity);
    json += "}";
    if(i<motionEngine.getBlockCount()-1) json += ",";
  }
  json += "]";
  server.send(200,"application/json",json);
}

void handleStatus() {
  motionEngine.update();
  String json = "{";
  json += "\"stepsPerSec\":" + String(motionEngine.getSpeed(),1) + ",";
  json += "\"direction\":\"" + String(motionEngine.getDirection() ? "Vooruit":"Achteruit") + "\",";
  int idx = motionEngine.getCurrentBlockIndex();
  json += "\"currentBlock\":" + String(idx) + ",";
  MotionBlock* b = motionEngine.getBlock(idx);
  if(b){
    json += "\"type\":" + String(b->type) + ",";
    json += "\"minSpeed\":" + String(b->minSpeed) + ",";
    json += "\"maxSpeed\":" + String(b->maxSpeed) + ",";
    json += "\"minDuration\":" + String(b->minDuration) + ",";
    json += "\"maxDuration\":" + String(b->maxDuration) + ",";
    json += "\"randomness\":" + String(b->randomness,'2') + ",";
    json += "\"intensity\":" + String(b->intensity);
  }
  json += "}";
  server.send(200,"application/json",json);
}

// ---------- Setup ----------
void setup() {
  Serial.begin(115200);
  for(int i=0;i<4;i++) pinMode(motorPins[i],OUTPUT);

  WiFi.begin(ssid,password);
  Serial.print("Verbinden met WiFi");
  while(WiFi.status() != WL_CONNECTED){ delay(500); Serial.print("."); }
  Serial.println("\nWiFi verbonden!");
  Serial.println(WiFi.localIP());

  server.on("/", handleRoot);
  server.on("/setBlock", handleSetBlock);
  server.on("/addBlock", handleAddBlock);
  server.on("/removeBlock", handleRemoveBlock);
  server.on("/direction", handleSetDirection);
  server.on("/setSpeedScale", handleSetSpeedScale);
  server.on("/getBlocks", handleGetBlocks);
  server.on("/status", handleStatus);
  server.begin();
}

// ---------- Loop ----------
void loop() {
  server.handleClient();

  unsigned long now = micros();
  motionEngine.update();
  float delayUs = 1000000.0 / motionEngine.getSpeed();
  if(now - previousMicros >= delayUs){
    previousMicros = now;
    MotionBlock* b = motionEngine.getBlock(motionEngine.getCurrentBlockIndex());
    bool dir = motionEngine.getDirection();

    for(int i=0;i<4;i++){
      digitalWrite(motorPins[i], steps[stepIndex][i]);
    }

    stepIndex += dir ? 1 : -1;
    if(stepIndex > 7) stepIndex = 0;
    if(stepIndex < 0) stepIndex = 7;
  }
}
