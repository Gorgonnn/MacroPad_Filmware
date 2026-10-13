
#include "PCAL6416A-SOLDERED.h"

PCAL6416A expander;

int vrijednostiTipkiA [8];
int vrijednostiTipkiB [8];
void odradiSerial();
bool provjera = false;
bool pisanje = false;



void setup()
{
    


    Serial.begin(115200);                        
    expander.begin();
    // A Strana <8 GPIO>
    expander.pinModePCAL(PCAL6416A_A0, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_A1, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_A2, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_A3, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_A4, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_A5, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_A6, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_A7, INPUT_PULLUP);

    // B strana <8 GPIO>
    expander.pinModePCAL(PCAL6416A_B0, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_B1, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_B2, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_B3, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_B4, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_B5, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_B6, INPUT_PULLUP);
    expander.pinModePCAL(PCAL6416A_B7, INPUT_PULLUP);
    

}

void loop()
{
    if (provjera == false){
      odradiSerial();
    }
    // Citam vrijednost A strane expandera i spremam u Array <vrijednostiTipkiA [8]>
    for(int i = 0; i <= PCAL6416A_A7; i++ ){
      if (expander.digitalReadPCAL(i) == 0 ) {
         vrijednostiTipkiA [i] = 1;
      }
      else{vrijednostiTipkiA [i] = 0;}
      }
    // Citam vrijednost B strane expandera i spremama u Array <vrijednostiTipkiB [8]>
      for(int i = 8; i <= PCAL6416A_B7; i++ ){
      if (expander.digitalReadPCAL(i) == 0 ) {
         vrijednostiTipkiB [ -8 + i] = 1;
      }
      else{vrijednostiTipkiB [-8 + i] = 0;}
      } 
    // Pisem vrijednosti na serial A strane expandera
      for (int stanje : vrijednostiTipkiA){
        if(pisanje == false){
          Serial.print("A ");
          pisanje = true;
        }
        Serial.print(stanje);
        Serial.print("");
      }
      Serial.print('\n');
    // Pisem vrijednost na serial B strane expandera
        for (int stanje : vrijednostiTipkiB){
        if(pisanje == true){
          Serial.print("B ");
          pisanje = false;
        } 
        Serial.print(stanje);
        Serial.print("");
      }
      Serial.println("");
      
    
                           
}

void odradiSerial(){
  
  if (Serial.available() > 0)
  {
    String poruka = Serial.readStringUntil('\n');
    poruka.trim();

    if (poruka == "Tko si ti"){
      Serial.println("MacroPad_v1");
      provjera = true;
    }
  }
  delay(1000);



}