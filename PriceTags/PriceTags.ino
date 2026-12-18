#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <LittleFS.h>
#include "src/epd/DEV_Config.h"
#include "src/epd/utility/EPD_2in13b_V4.h"
#include "src/epd/GUI_Paint.h"
#include <stdlib.h>
#include <string.h>



// Upload the data directory to LittleFS to install the web form.

// WiFi
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

ESP8266WebServer server(80);

#define EPD_WIDTH   EPD_2IN13B_V4_WIDTH
#define EPD_HEIGHT  EPD_2IN13B_V4_HEIGHT

char text1[32] = "SALE";
char text2[32] = "IP";
char text3[32] = "";
char text4[32] = "1.00";
char text5[32] = "";
char text6[32] = "";
char bestBefore[32] = "";

bool redModeEnabled = false;
bool monoBaseValid = false;
UBYTE partialUpdates = 0;
const UBYTE MaxPartialUpdates = 5;

UBYTE *BlackImage = NULL;
UBYTE *RedImage   = NULL;
const UWORD ImageSize = ((EPD_WIDTH + 7) / 8) * EPD_HEIGHT;


bool updateDisplay() {
    if (BlackImage == NULL) {
      // One allocation owns both frames for the lifetime of the application.
      BlackImage = (UBYTE *)malloc(2 * ImageSize);
      if (BlackImage == NULL) {
        Serial.println("Display update failed: frame-buffer allocation failed");
        return false;
      }
      RedImage = BlackImage + ImageSize;
    }

    char priceWithCurrency[32];

    strncpy(priceWithCurrency, text4, sizeof(priceWithCurrency) - 1);
    priceWithCurrency[sizeof(priceWithCurrency) - 1] = '\0';

    strncat(priceWithCurrency, "$", sizeof(priceWithCurrency) - strlen(priceWithCurrency) - 1);

    int textWidth = strlen(text4) * Font24.Width; 
    int saleHeadingWidth = strlen(text1) * Font24.Width;
    int textWidth5 = strlen(text5) * Font20.Width;
    int shopNameWidth = strlen(text6) * Font12.Width;
    int textHeight = Font20.Height;    
    int x0 = 220 - textWidth - textWidth5 - 20;
    int y0 = 90;

    if (strcmp(text2, "IP") == 0) {
       strncpy(text3, WiFi.localIP().toString().c_str(), sizeof(text3) - 1);
       text3[sizeof(text3) - 1] = '\0';
    }
    else {}
  
    if (!redModeEnabled) {
      Paint_NewImage(BlackImage, EPD_WIDTH, EPD_HEIGHT, 270, WHITE);
      Paint_Clear(WHITE);
      Paint_NewImage(RedImage, EPD_WIDTH, EPD_HEIGHT, 270, WHITE);
      Paint_Clear(WHITE);

      Paint_SelectImage(BlackImage);
      Paint_DrawString_EN(124 - (shopNameWidth / 2),  5,  text6, &Font12, WHITE, BLACK); //12
      Paint_DrawString_EN(5,   35, text2, &Font20, WHITE, BLACK); //20
       if (text2 == "IP") {
      Paint_DrawString_EN(5, 55, WiFi.localIP().toString().c_str(), &Font20, WHITE, BLACK);
    }
    else {}
      Paint_DrawString_EN(5,   55, text3, &Font20, WHITE, BLACK); //20
      Paint_DrawString_EN(220 - textWidth, 90, priceWithCurrency, &Font24, WHITE, BLACK); //24
      Paint_DrawString_EN(5,  110, bestBefore, &Font12, WHITE, BLACK); //12
    }
    else {
      Paint_NewImage(BlackImage, EPD_WIDTH, EPD_HEIGHT, 270, WHITE);
      Paint_Clear(WHITE);
      Paint_NewImage(RedImage, EPD_WIDTH, EPD_HEIGHT, 270, BLACK);
      Paint_Clear(BLACK);
      
      Paint_SelectImage(RedImage);
      Paint_DrawRectangle(0, 0, 250, 30, WHITE, DOT_PIXEL_1X1, DRAW_FILL_FULL);
      Paint_DrawString_EN(124 - (saleHeadingWidth/2),  5,  text1, &Font24, WHITE, RED); //24
      Paint_DrawString_EN(5,   35, text2, &Font20, WHITE, WHITE); //20
      Paint_DrawString_EN(5,   55, text3, &Font20, WHITE, WHITE); //20
      Paint_DrawString_EN(220 - textWidth, 90, priceWithCurrency, &Font24, WHITE, WHITE); //24
      Paint_DrawString_EN(x0, y0, text5, &Font20, WHITE, WHITE); //20
      Paint_DrawString_EN(5,  110, bestBefore, &Font12, WHITE, WHITE); //12
      if (strcmp(text5, "") == 0) {} 
        else {
          Paint_DrawLine(x0, y0 + textHeight, x0 + textWidth, y0, WHITE, DOT_PIXEL_2X2, LINE_STYLE_SOLID);
       }
      
    }
  
    const unsigned long started = millis();
    if (redModeEnabled) {
      monoBaseValid = false;
      Serial.println("Display: full color refresh");
      if (!EPD_2IN13B_V4_Init()) return false;
      if (!EPD_2IN13B_V4_Display(BlackImage, RedImage)) return false;
      EPD_2IN13B_V4_Sleep();
    } else {
      const bool fullUpdate = !monoBaseValid || partialUpdates >= MaxPartialUpdates;
      monoBaseValid = false; // A failed operation requires a fresh base next time.
      Serial.println(fullUpdate ? "Display: full B/W base refresh" : "Display: B/W partial refresh");
      if (!EPD_2IN13B_V4_DisplayMono(BlackImage, fullUpdate)) return false;
      monoBaseValid = true;
      partialUpdates = fullUpdate ? 0 : partialUpdates + 1;
    }
    Serial.printf("Display update completed in %lu ms\n", millis() - started);
    return true;
}

void handleRoot() {
  File file = LittleFS.open("/index.html", "r");
  if (!file) {
    server.send(404, "text/plain", "File not found");
    return;
  }
  String html = file.readString();
  file.close();

  html.replace("{text1}", String(text1));
  html.replace("{text2}", String(text2));
  html.replace("{text3}", String(text3));
  html.replace("{text4}", String(text4));
  html.replace("{text5}", String(text5));
  html.replace("{text6}", String(text6));
  html.replace("{redModeChecked}", redModeEnabled ? "checked" : "");
  html.replace("{mhd}", String(bestBefore));

  server.send(200, "text/html", html);
}

void handleUpdate() {
  if (server.hasArg("text1")) {
    strncpy(text1, server.arg("text1").c_str(), sizeof(text1) - 1);
    text1[sizeof(text1) - 1] = '\0';
  }
  if (server.hasArg("text2")) {
    strncpy(text2, server.arg("text2").c_str(), sizeof(text2) - 1);
    text2[sizeof(text2) - 1] = '\0';
  }
  if (server.hasArg("text3")) {
    strncpy(text3, server.arg("text3").c_str(), sizeof(text3) - 1);
    text3[sizeof(text3) - 1] = '\0';
  }
  if (server.hasArg("text4")) {
    strncpy(text4, server.arg("text4").c_str(), sizeof(text4) - 1);
    text4[sizeof(text4) - 1] = '\0';
  }
  if (server.hasArg("text5")) {
    strncpy(text5, server.arg("text5").c_str(), sizeof(text5) - 1);
    text5[sizeof(text5) - 1] = '\0';
  } 
  if (server.hasArg("mhd")) {
    strncpy(bestBefore, server.arg("mhd").c_str(), sizeof(bestBefore) - 1);
    bestBefore[sizeof(bestBefore) - 1] = '\0';
  }
  if (server.hasArg("text6")) {
    strncpy(text6, server.arg("text6").c_str(), sizeof(text6) - 1);
    text6[sizeof(text6) - 1] = '\0';
  }
  
  if (server.hasArg("redMode")) {
    redModeEnabled = true;
  } else {
    redModeEnabled = false;
  }
  
  if (!updateDisplay()) {
    server.send(503, "text/plain; charset=utf-8",
      "Display update failed. Please try again.");
    return;
  }
  
server.send(200, "text/html", 
  "<!DOCTYPE html>"
  "<html lang='en'>"
    "<head>"
      "<meta charset='UTF-8'>"
      "<title>Display updated</title>"
      "<style>"
        "body { margin:0; padding:0; font-family: Arial, sans-serif; background:#f2f2f2; }"
        ".container { display: flex; justify-content: center; align-items: center; min-height: 100vh; }"
        ".message-box { background:#fff; padding:40px; border-radius:20px; box-shadow: 0 2px 8px rgba(0,0,0,0.1); text-align: center; width:100%; max-width:fit-content; scale: 160%; }"
        "a.button { display:inline-block; margin-top:20px; padding:12px 20px; background:#007BFF; color:#fff; text-decoration:none; border-radius:4px; }"
      "</style>"
    "</head>"
    "<body>"
      "<div class='container'>"
        "<div class='message-box'>"
          "<h1>Display updated</h1>"
          "<a class='button' href='/'>Back</a>"
        "</div>"
      "</div>"
    "</body>"
  "</html>"
);
}



void setup() {
    Serial.begin(115200);

    DEV_Module_Init();
    printf("Started\r\n");

    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) {
      Serial.print(".");
      delay(200);
    }
    Serial.println("\nWi-Fi connected");
    Serial.println("IP address: " + WiFi.localIP().toString());

    if (!LittleFS.begin()) {
      Serial.println("LittleFS mount failed");
      return;
    }

    server.on("/", handleRoot);
    server.on("/update", handleUpdate);

    server.begin();
    Serial.println("HTTP server running");

    if (!updateDisplay()) {
      Serial.println("Initial display update failed; retry using /update");
    }
}

void loop() {
    server.handleClient();
}
