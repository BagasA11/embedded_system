#define D0 16
#define D1 5
#define D2 4
#define D3 0
#define D4 2

#define POT A0
#define LED1 D0 
#define LED2 D1
#define LED3 D2
#define LED4 D3
#define LED5 D4
#define LED6 14
#define LED7 12
#define LED8 13
#define LED9 15

uint8_t ledPins[]={LED1,LED2,LED3,LED4,LED5,LED6,LED7,LED8,LED9};
bool ledState[9];
bool modeON[5]={false,false,false,false,false};
uint8_t mode=0x0;
unsigned long current;
unsigned long modeDelay=1000;

unsigned long last[5];

uint8_t getMode(int adc);
void readMode(int adc);
void LEDSTATE(bool mode);

// void turnON();
// void turnOFF();
// void rowON(uint8_t start, uint8_t end,int length);
// void rowOFF(uint8_t start, uint8_t end, int length)
// void mode_one();
// void mode_two();
// void mode_three();
// void mode_four();
// void mode_five();


void setup(){
  Serial.begin(115200);
  pinMode(LED1,OUTPUT);
  pinMode(LED2,OUTPUT);
  pinMode(LED3,OUTPUT);
  pinMode(LED4,OUTPUT);
  pinMode(LED5,OUTPUT);
  pinMode(LED6,OUTPUT);
  pinMode(LED7,OUTPUT);
  pinMode(LED8,OUTPUT);
  pinMode(LED9,OUTPUT);
  turnOFF();
}
// bool isonline=false;


uint8_t getMode(int adc){
  uint8_t mode = map(adc,0,1023,1,5);
  return mode;
}

void readMode(int adc){
  if (mode != getMode(adc)){
    mode=getMode(adc);
    turnOFF();
    digitalWrite(ledPins[mode-1],HIGH);
    delay(600);
    turnOFF();
    for(int i=0;i<5;i++){
      last[i]=millis();
      modeON[i]=false;
    }
  }
  
}

void LEDSTATE(bool mode){
  for(int i=0;i<9;i++){
    ledState[i]=mode;
  }
}

void turnON(){
  for(int i = 0;i<9;i++){
    digitalWrite(ledPins[i],HIGH);
    ledState[i]=true;
  } 
}

void turnOFF(){
  for(int i = 0;i<9;i++){
    digitalWrite(ledPins[i],LOW);
    ledState[i]=false;
  } 
}

void rowON(uint8_t start, uint8_t end, int length){
  if (length>9){
    return;
  }
  for (uint8_t i=start;i<end;i++){
    digitalWrite(ledPins[i],HIGH);
  }
}

void rowOFF(uint8_t start, uint8_t end, int length){
  if (length>9){
    return;
  }
  for (uint8_t i=start;i<end;i++){
    digitalWrite(ledPins[i],LOW);
  }
}

void sliding_delay(uint8_t start, uint8_t end,unsigned long delayms){
  for(uint8_t i = start; i<end;i++){
    turnOFF();
    digitalWrite(ledPins[i],HIGH);
    delay(delayms);
  }
  turnOFF();
  delay(delayms);
}

void sliding_back_delay(uint8_t start, uint8_t end,unsigned long delayms){
  for(uint8_t i = end; i>start;i--){
    turnOFF();
    digitalWrite(ledPins[i],HIGH);
    delay(delayms);
  }
  turnOFF();
  delay(delayms);
}


void mode_one() {
  unsigned long now = millis();

  if(!modeON[0]){
    turnON();
    modeON[0] = true;
    Serial.print("mode ");
    Serial.println(modeON[0]);
    last[0]=now;
  }
  // last[0]=now;
  if((now-last[0]>=500) && modeON[0]){
    Serial.println("off mode1");
    turnOFF();
  }
  if(now-last[0]>=1000){
    modeON[0]=false;
    last[0]=now;
    Serial.println("exit mode 1");
  }
}

void mode_two(bool side){
  if (side){
    rowON(0,3,9);
    rowOFF(4,8,9);
  } else{
    rowOFF(0,3,9);
    rowON(4,8,9);
  }

}

void mode_three(){
  sliding_delay(0,9,200);
}

void mode_four(){
  sliding_back_delay(0,9,200);
}

void mode_five(bool side){
  if (side){
    sliding_delay(0,9,200);
  } else{
    sliding_back_delay(0,9,200);
  }
}

bool side=false;

void loop(){
  int adc=analogRead(POT);
  // Serial.println(getMode(adc));

  if(millis()-current>modeDelay){
    current=millis();
    readMode(adc);
    Serial.println(mode);
    // isonline = !isonline;
    side=!side;
  }

  if(mode==1){
    // last[0]=millis();
    mode_one();
  } 
  if(mode == 2){
    last[1]=millis();
    mode_two(side);
  }
  if(mode == 3){
    last[2]=millis();
    mode_three();
  }
  if(mode == 4){
    last[3]=millis();
    mode_four();
  }
  if(mode==5){
    last[4]=millis();
    mode_five(side);
  }
  
}