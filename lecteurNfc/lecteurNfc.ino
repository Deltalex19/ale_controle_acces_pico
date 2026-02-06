#include <Wire.h>
#include <PN532_I2C.h>
#include <PN532.h>

PN532_I2C pn532i2c(Wire);
PN532 nfc(pn532i2c);	

/******************Initialisation Lecteur RFID*********************/
void InitLecteurNfc(){
  Serial.println("Initialisation du lecteur NFC");
  uint32_t versiondata=0;
  while(! versiondata){
  Serial.print(".");
  nfc.begin();
  delay(1000);
  versiondata = nfc.getFirmwareVersion();
  }
  Serial.println("");
  Serial.println("Lecteur Nfc ok");
  nfc.SAMConfig();     
}
/******************************************************************/
void setup(void) 
{ delay(3000); 
  Serial.begin(115200);
  delay(1000);
  InitLecteurNfc();
  Serial.println("Approchez votre Tag...");
}

  void loop(void) {
  uint8_t success;
  uint8_t uidLength;
  uint8_t uid[] = {0, 0, 0, 0};  
  success = nfc.readPassiveTargetID(
              PN532_MIFARE_ISO14443A,
              uid,
              &uidLength
            );

  if (success) {
    Serial.println("Tag ISO14443A trouvé");
    Serial.print("UID : ");

    // Balayage du tableau uid[]
    for (uint8_t i = 0; i < uidLength; i++) {
      if (uid[i] < 0x10) Serial.print("0"); // joli affichage
      Serial.print(uid[i], HEX);
      Serial.print(" ");
    }
    Serial.println();
  }

  delay(2000);
}

