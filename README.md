# Laivanupotus (Sähköpaja ELEC-A4011)

ESP32-mikrokontrollerille kehitetty laivanupotuspeli. Projektissa käytettiin neljää 16x16 LED-matriisia ja kuutta HW-040 -säätönuppia. Yhdellä pelaajalla on käytössään kaksi näyttöä, joista toinen on laivojen
asettamista ja toinen laivojen ampumista varten. Samoin yhdellä pelaajalla on kolme säätönuppia, joista kahdella ohjataan riviä ja saraketta ja kolmannella suuntaa laivalle, kun sitä ollaan asettamassa laudalle.


## Käyttö

#### Edellytykset
- Visual Studio Code
- PlatformIO
- 2x ESP32

#### Kytkentä
- Kytke kiertoanturit (rotary encoder) ja LED-matriisin datakaapeli niille sopiviin pinneihin. Päivitä `constants.h -> CONTROL_PINS` ja `constants.h -> LED_SETTINGS` vastaamaan kytkentöjä.
  Kytkennät voi tehdä valmiiksi syötettyjen pinnien mukaan, tai niitä voi muuttaa tarpeen tullen.
- [Selvitä ESP:ien MAC-osoitteet](https://randomnerdtutorials.com/get-change-esp32-esp8266-mac-address-arduino/) ja tallenna ne `constants.h -> MAIN_BOARD_MAC_ADDRESS / SECONDARY_BOARD_MAC_ADDRESS`.

#### RobustQuadrature-bugi
Kiertoantureiden aseman virheettömään lukemiseen tarvittava RobustQuadrature-kirjasto ei kirjoittamishetkellä käänny, ellei siihen tee pientä muokkausta. Avaa tiedosto `RobustQuadrature.h`, joka löytyy polun
  `.pio/libdeps/esp32dev/RobustQuadrature/src/RobustQuadrature.h` takaa. Vaihda sen ensimmäinen muuttuja staattiseksi, eli muuta `volatile int32_t check = 0;` muotoon `static volatile int32_t check = 0;`.

#### Ohjelman lähettäminen
- Toinen ESP on päälaite, joka pitää kirjaa pelitilanteesta.
- Se ESP, jonka MAC-osoite on asetettu muuttujaan `constants.h -> MAIN_BOARD_MAC_ADDRESS` on päälaite. Lähetä tälle ESP:lle ohjelma, jossa `constants.h -> PLAYER_DEVICE_INDEX = 0`.
- Lähetä `constants.h -> SECONDARY_BOARD_MAC_ADDRESS` vastaavaan ESP:iin ohjelma, jossa `constants.h -> PLAYER_DEVICE_INDEX = 1`.

#### Pelaaminen
- Kytke matriiseihin virrat. Yksi yhteinen 5 V jännitelähde riittää.
- Kytke ensin toissijaiseen ESP:iin virrat ja sitten ensisijaiseen. Näytöillä pitäisi näkyä himmeä sininen väri ja pelin voi aloittaa.
- Ensisijaisen ESP:in piuhan irrottaminen ja uudelleenkytkentä nollaa pelin. Se myös korjaa tilanteen, jos näytöt loistavat täydellä teholla tai niillä ei näy mitään.


## Mukauttaminen
`constants.h` sisältää globaaleja muuttujia, joita säätämällä voi muuttaa pelin kytkentöjä tai toiminnallisuutta.
Tällä hetkellä säädettävissä ovat:
- pelikentän koko
- pelikentän keskitys
- laivojen määrä
- laivojen pituus
- värivalinnat
- näytön kirkkaus

## OLED
Projekti sisältää myös `OLED`-luokan, jota käyttämällä pelilaudan voi piirtää yksiväriselle OLED-näytölle LED-matriisien sijaan. Näytön on oltava [u8g2](https://github.com/olikraus/u8g2)-yhteensopiva.
Luokka oli käytössä varhaisessa vaiheessa kehitystä, ja sen käyttöönotto vaatii mukauttamista. OLED-näyttö kytketään ESP32:n I2C-väylään ja se tarvitsee ylösvetovastuksen.

## Kirjastot
Projekti käyttää seuraavia kirjastoja:
- [Adafuit Neopixel](https://github.com/adafruit/adafruit_neopixel)
- [RobustQuadrature](https://github.com/wagenadl/robustquadrature)
- [u8g2](https://github.com/olikraus/u8g2)
