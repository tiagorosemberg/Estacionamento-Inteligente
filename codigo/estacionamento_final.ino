#include <HCSR04.h>
#include <PubSubClient.h>
#include <ESP8266WiFi.h>

#define SSID "SUA-REDE"
#define PASSWORD "SUA-SENHA"
// Coloque aqui as suas credenciais de rede

#define ID_ESP 1
// Coloque aqui o número do ESP (1, 2 ou 3)

byte trigPin1 = 5; //D1
byte trigPin2 = 4; //D2
byte echoPin1 = 12; //D6
byte echoPin2 = 13; //D7
byte redPin1 = 2; //D4
byte redPin2 = 15; //D8
byte greenPin1 = 14; //D5
byte greenPin2 = 16; //D0




byte reds[2] = {redPin1, redPin2};
byte greens[2] = {greenPin1, greenPin2};
byte trigs[2] = {trigPin1, trigPin2};
byte echos[2] = {echoPin1, echoPin2};

HCSR04 hc1(trigPin1, echoPin1);
HCSR04 hc2(trigPin2, echoPin2);

HCSR04* hcs[2] = {&hc1, &hc2};

const char* ssid = SSID;
const char* password = PASSWORD;

const char* mqtt_server = "mqtt-dashboard.com";
const int mqtt_port = 1883;

WiFiClient espClient;
PubSubClient client(espClient);

long lastMsg = 0;
char msg[50];
int value = 0;

void setup_wifi() {

  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  randomSeed(micros());

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}


void reconnect() {
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    String clientId = "ESP8266Client-";
    clientId += String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      client.publish("usuario", "hello world");
      client.subscribe("estacionamento/vagas");
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}
void setup(){


  Serial.begin(9600);
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);

  int i;
  for (i = 0; i < 2; i++){
    pinMode(reds[i], OUTPUT);
    pinMode(greens[i], OUTPUT);
    pinMode(trigs[i], OUTPUT);
  }
  pinMode(echoPin1, INPUT);
  pinMode(echoPin2, INPUT);
  }

void loop()
{

  if (!client.connected()){
    reconnect();
  }
  client.loop();

  float dist;
  int i = 0;
  int vagas[2] = {0, 0};
  
  long now = millis();
  if (now - lastMsg > 500) {
    lastMsg = now;
    for(i = 0; i < 2; i++){
      dist = hcs[i]->dist();
      if (dist <= 12 && dist > 0){
        digitalWrite(reds[i], HIGH);
        digitalWrite(greens[i], LOW);
        vagas[i] = 0;
      } else if(dist > 0){
        digitalWrite(reds[i], LOW);
        digitalWrite(greens[i], HIGH);
        vagas[i] = 1;
      } else {
        digitalWrite(reds[i], HIGH);
        digitalWrite(greens[i], HIGH);
      }
      delay(500);
    }
      
      snprintf (msg, 50, "{\"esp\":%d,\"vagas\":[%d,%d]}",ID_ESP, vagas[0], vagas[1]);
      Serial.print("Publish message: ");
      Serial.println(msg);
      client.publish("estacionamento/vagas", msg);
  }

    delay(500);
}
