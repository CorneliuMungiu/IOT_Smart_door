# Smart Safe Door (ESP32 Secure Lock)

## Introducere

Securitatea locuinței și controlul accesului reprezintă prioritați fundamentale în era IoT. Acest proiect implementează un **Sistem Inteligent de Securizare a Ușii (Smart Safe Door)**, utilizând un microcontroller ESP32. Sistemul combină controlul fizic robust (Servomotor) cu o interfață digitală modernă (Bluetooth Low Energy + Web), oferind o soluție completă de acces securizat, monitorizare și alertare în caz de urgență.

## Context

În sistemele clasice de control acces, utilizatorul este limitat la chei fizice sau tastaturi numerice simple. Acestea nu oferă istoric, nu pot fi controlate de la distanță și nu au mecanisme de siguranță "stealth". Acest proiect răspunde acestor nevoi printr-o soluție embedded care transformă o ușă obișnuită într-una inteligentă, controlabilă direct din browserul telefonului sau laptopului, fără a necesita instalarea de aplicații dedicate (datorită Web Bluetooth API).

## Descrierea Proiectului

Obiectivul acestui proiect este construirea unui sistem de securitate care:
1.  **Controlează Accesul**: Acționează un mecanism de blocare (Servomotor) pe baza unui cod PIN securizat.
2.  **Oferă Interfață Web Modernă**: Permite deblocarea și monitorizarea printr-o aplicație Web (PWA) cu design Glassmorphism.
3.  **Monitorizează Activitatea**: Păstrează un istoric local al tuturor deschiderilor (Data și Ora).
4.  **Securitate Avansată**:
    *   **Lockout**: Blochează sistemul timp de 10 secunde după 3 încercări greșite.
    *   **Panic Code**: Un cod special ("9999") care deschide ușa (pentru a nu alerta atacatorul) dar declanșează o alarmă silențioasă pe ecranul dispozitivului ("911 Called").

## Arhitectură

### Prezentare Generală a Sistemului

Sistemul este construit în jurul **ESP32**, ales pentru capabilitățile sale duale (Bluetooth + WiFi) și putere de procesare.
-   **Intrare**: Comenzi via Bluetooth (Phone/PC).
-   **Procesare**: ESP32 (Validare PIN, Logică Lockout, Panic Mode).
-   **Ieșire**:
    *   Servomotor (Mecanism fizic).
    *   LCD I2C (Feedback vizual local).
    *   Interfață Web (Feedback vizual distanță).

### Hardware
*   **Microcontroller**: ESP32 DevKit V1.
*   **Actuator**: Servomotor (SG90 sau MG996R) conectat la Pinul 19.
*   **Afișaj**: LCD 1602 cu adaptor I2C (SDA=26, SCL=27).
*   **Comunicație**: Bluetooth Low Energy (BLE).

![image](arhitectura.jpeg)

### Software (Firmware)
Firmware-ul este scris în **C++** folosind PlatformIO.
*   **BLE Server**: Expune un serviciu securizat pentru a primi comenzi (PIN).
*   **Logică de Securitate**:
    *   Numără încercările eșuate.
    *   Activează temporizatorul de blocare (non-blocking `millis()`).
    *   Diferențiază PIN-ul corect ("1234") de cel de panică ("9999").

```cpp
// Exemplu logică Panic Code
if (value == PANIC_PASSWORD) {
     lcd.print("911 Called!!!   "); // Mesaj discret doar pe LCD
     Serial.println("PANIC: 911 Called");
}
```

### Software (Web Interface)
Interfața este o aplicație web modernă care rulează direct în browser (Chrome/Edge) folosind **Web Bluetooth API**.
*   **Tehnologii**: HTML5, CSS3 (Glassmorphism), JavaScript (Vanilla).
*   **Funcționalități**:
    *   **Auto-Submit**: Comanda pleacă automat la introducerea a 4 cifre.
    *   **Activity Dictionary**: Salvează istoric local (`localStorage`) cu data/ora fiecărei acțiuni.
    *   **Secure Feedback**: Afișează "Unlocked" pentru codul real și cel de panică, dar "Wrong Password" pentru restul.
![image](uipng.png)

## Rezultate

Sistemul funcționează ca un produs finit robust. Interfața web se conectează în câteva secunde la ESP32, iar latența comenzilor este insesizabilă.
Mecanismul de **Panic Code** a fost testat cu succes: utilizatorul introduce `9999`, ușa se deschide normal (nu trezește suspiciuni), dar ecranul LCD afișează alerta critică.
Istoricul activității reține datele chiar și după închiderea browserului, oferind o evidență clară a accesului.

![image](proiect.jpeg)

## Concluzii

Acest proiect demonstrează cum un microcontroller accesibil (ESP32) poate sta la baza unui sistem de securitate complex. Am integrat concepte de **embedded security** (lockout, panic codes) cu **web development** modern (PWA, LocalStorage, Web BLE), rezultând un dispozitiv care este atât sigur, cât și foarte ușor de utilizat (User Friendly).

## Referințe
1.  **Espressif Systems**: [ESP32 BLE Documentation](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/api-reference/bluetooth/index.html)
2.  **MDN Web Docs**: [Web Bluetooth API](https://developer.mozilla.org/en-US/docs/Web/API/Web_Bluetooth_API)
3.  **PlatformIO**: [ESP32 Servo Library](https://github.com/madhephaestus/ESP32Servo)