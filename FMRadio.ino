    /////////////////////////////////////////////////////////////////
   //                 Arduino FM Radio Project                    //
  //       Get the latest version of the code here:              //
 //     📥 http://educ8s.tv/arduino-fm-radio-project            //
/////////////////////////////////////////////////////////////////

#include "TEA5767N.h"  //https://github.com/mroger/TEA5767
#include "LCD5110_Graph.h" //http://www.rinkydinkelectronics.com/library.php?id=48
 
LCD5110 lcd(8,9,10,12,11);
//SCK: Pin for Clock Signal
//MOST: Pin for Data Transfer
//DC: Pin for Register Select Data/Command
//RST: Pin for Reset
//CS: Pin for Chip Select
//Pin 8:CLK Pin9:Din Pin10:DC Pin11:CE Pin12:RST

TEA5767N radio = TEA5767N();

extern unsigned char BigNumbers[];
extern unsigned char TinyFont[];

extern uint8_t splash[];
extern uint8_t signal5[];
extern uint8_t signal4[];
extern uint8_t signal3[];
extern uint8_t signal2[];
extern uint8_t signal1[];

int analogPin = 0;
int val = 0; 
int frequencyInt = 0;
float frequency = 0;
float previousFrequency = 0;
int signalStrength = 0;
// Set Arduino Pins
int inPin3 = 3;
int inPin4 = 4;
int inPin5 = 5;
int inPin6 = 6;
int inPin7 = 7;

//Initialize array array index as zero 
int i = 0;
//Store Play/Mute in mode == 0 Play mode == 1 Mute
int mode = 0;
//Store StereoNoise Cancelling Button value
int val3 = 0;
//Input Digital/Analog Button and store in val4 initialize to 0
int val4 = 0;
//Input Channel+ Button in Digital Mode and store in val5 initialize to 0
int val5 = 0;
//Input Channel- Button Digital Mode and store in val6 initialize to 0
int val6 = 0;
//Input Play/Mute Button Digital Mode and store in val7 initialize to 0
int val7 = 0;
//Stores radiomode == 0 Digital Buttons radiomode == 1 Analog
int radiomode = 0;
//Stereo mode initialize to 0
int stmode = 0;
float sFrequency[] = {91.1,91.9,92.7,93.5,94.3,95.0,98.3,100.1,101.3,102.9,104.0,106.4};
//LED Output Stereo
const int LEDPin = 2;
float newFrequency=0;
//Set Old Fequency
float oldFrequency = sFrequency[0];
void setup() 
{
  //Set LCD Contrast
  lcd.setContrast(70);
  //radio.setMonoReception();
  //Set Pin2 Output
  pinMode(LEDPin, OUTPUT);
  //Set Nano pin D3 as Input 
  pinMode(inPin3,INPUT_PULLUP);
  //Set Nano pin D4 as Input 
  pinMode(inPin4,INPUT_PULLUP);
  //Set Nano pin D5 as Input
  pinMode(inPin5,INPUT_PULLUP);
  //Set Nano pin D6 as Input
  pinMode(inPin6,INPUT_PULLUP);
  //Set Nano pin D7 as Input
  pinMode(inPin7,INPUT_PULLUP);
  radio.setStereoReception();
  delay(100);
  radio.setStereoNoiseCancellingOff();
  delay(100);
  digitalWrite(LEDPin, HIGH);
  newFrequency = sFrequency[i];
  radio.selectFrequency(sFrequency[i]);
  initScreen();
  showSplashScreen();
  Serial.begin(9600);
}
 
void loop() {
//Read Analog/Digital Button
  val4 = digitalRead(inPin4);
  delay(10);
  if (radiomode == 0) {
    radio_button();
    printRadioMode(radiomode);
  }
  else {
    radio_analog();
    printRadioMode(radiomode);
  }

  if (val4 == 0){    
    if(radiomode == 0)
    {
      //radio_button();      
      radiomode = 1;
      if (frequency == 0) {
        radio_analog();
      }
      radio.selectFrequency(frequency);
    }
    else {
      //radio_analog();      
      radiomode = 0;
      radio.selectFrequency(sFrequency[i]);
    }
  }
  //Read Play/Mute Button and store in val7
  val7 = digitalRead(inPin7); //Read Play/Mute button
  delay(10);

  if (val7 == 0){    
    if(mode == 0)
    {
      radio.mute();
      mode = 1;
    }
    else {
      radio.turnTheSoundBackOn();
      mode = 0;
    }
  }
  //Read Stereo Noise Cancelling Button
  val3 = digitalRead(inPin3);
  delay(10);
  if (val3 == 0){    
    if(stmode == 0)
    {
      radio.setStereoNoiseCancellingOff();
      stmode = 1;
      digitalWrite(LEDPin, HIGH);
    }
    else {
      radio.setStereoNoiseCancellingOn();
      stmode = 0;
      digitalWrite(LEDPin, LOW);
    }
  }
}

void radio_button()
{
  
  //Read Channel+ Button and store in val5
  val5 = digitalRead(inPin5);
  delay(10);
  //Read Channel- Button and store in val5
  val6 = digitalRead(inPin6);
  delay(10);  
  if (val5 == 0){
    i++;
    if(i == 12)
    {
      i = 0;
    }
    newFrequency = sFrequency[i];    
  }
  if (val6 == 0){
    i--;
    if(i == -1)
    {
      i = 11;
    }
    newFrequency = sFrequency[i];
  }
  if(oldFrequency != newFrequency)
  {
    radio.selectFrequency(sFrequency[i]);
    oldFrequency = sFrequency[i];
  }
  
  lcd.clrScr();
  printSignalStrength();
  printStereo();
  printFrequency(sFrequency[i]);
  delay(50);
}
void radio_analog()
{
    for(int j=0;j<30;j++)
  {
     val = val + analogRead(analogPin); 
     delay(1);
  }
  
  val = val/30;
  frequencyInt = map(val, 0, 1024, 8800, 10800); //Analog value to frequency from 88.0 MHz to 108.00 MHz 
  float frequency = frequencyInt/100.0f;

  if(frequency - previousFrequency >= 0.1f || previousFrequency - frequency >= 0.1f)
  {
    lcd.clrScr();
    radio.selectFrequency(frequency);
    printSignalStrength();
    printStereo();
    printFrequency(frequency);
    previousFrequency = frequency;    
  }
  
  lcd.clrScr();
  printSignalStrength();
  printStereo();
  printFrequency(frequency);
  delay(50); 
  val = 0; 

}
void initScreen()
{
  lcd.InitLCD();
  lcd.setFont(BigNumbers);
  lcd.clrScr();
}

void showSplashScreen()
{
  lcd.drawBitmap(0, 0, splash, 84, 48);
  lcd.update();  
  delay(3000);
  lcd.clrScr();
  lcd.update();
}

void printFrequency(float frequency)
{
  String frequencyString = String(frequency,1);
  if(frequencyString.length() == 4)
  {
    lcd.setFont(BigNumbers);
    lcd.print(frequencyString,14,12);
    lcd.update();
  }
  else
  {
    lcd.setFont(BigNumbers);
    lcd.print(frequencyString,0,12);
    lcd.update();
  }
}
void printStereo()
{
    boolean isStereo = radio.isStereo();
    if(isStereo)
    {
      lcd.setFont(TinyFont);
      lcd.print("STEREO",55,2);
    }else
    {
      lcd.setFont(TinyFont);
      lcd.print("MONO",55,2);
    }
}
void printRadioMode(int radiomode)
{
    if(radiomode == 0)
    {
      lcd.setFont(TinyFont);
      lcd.print("DIGITAL",37,37);
    }else
    {
      lcd.setFont(TinyFont);
      lcd.print("ANALOG",37,37);
    }
}
void printSignalStrength()
{
  signalStrength = radio.getSignalLevel();
  String signalStrenthString = String(signalStrength);
  if(signalStrength >=15)
  {
    lcd.drawBitmap(1, 1, signal5, 17 , 6);
  }else if(signalStrength >=11 && signalStrength <15)
  {
    lcd.drawBitmap(1, 1, signal4, 17 , 6);
  }
  else if(signalStrength >=9 && signalStrength <11)
  {
    lcd.drawBitmap(1, 1, signal3, 17 , 6);
  }
   else if(signalStrength >=7 && signalStrength <9)
  {
    lcd.drawBitmap(1, 1, signal2, 17 , 6);
  }
   else if(signalStrength <7)
  {
    lcd.drawBitmap(1, 1, signal1, 17 , 6);
  }
}

