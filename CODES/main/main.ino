#include <Arduino.h>
#include <Servo.h>
constexpr byte Trig=4, Echo=5, Red=6, Green=7, Piezo=3, Pan=9;
constexpr int CloseCm=50, AlarmCm=15;
Servo head;
int angle=90, step=10;
unsigned long nextPing;
void setup() {
  pinMode(Trig,OUTPUT); pinMode(Echo,INPUT);
  pinMode(Red,OUTPUT); pinMode(Green,OUTPUT); pinMode(Piezo,OUTPUT);
  Serial.begin(115200);
  head.attach(Pan); head.write(angle);
  nextPing=millis()+500;
}
void loop() {
  if ((long)(millis()-nextPing)<0) return;
  digitalWrite(Trig,LOW); delayMicroseconds(2);
  digitalWrite(Trig,HIGH); delayMicroseconds(10); digitalWrite(Trig,LOW);
  unsigned long echo=pulseIn(Echo,HIGH,25000);
  bool valid=echo && echo<=23200;
  bool near=valid && echo<=CloseCm*58UL;
  digitalWrite(Red,near); digitalWrite(Green,valid && !near);
  if (valid && echo<=AlarmCm*58UL) tone(Piezo,4000,90);
  Serial.print(angle); Serial.print(',');
  Serial.print(valid ? echo / 58.0 : -1.0, 1); Serial.print(',');
  Serial.println(!valid ? 'N' : echo <= AlarmCm*58UL ? 'A' : near ? 'R' : 'G');
  if (angle>=150 || angle<=30) step=-step;
  angle+=step; head.write(angle);
  nextPing=millis()+160;
}