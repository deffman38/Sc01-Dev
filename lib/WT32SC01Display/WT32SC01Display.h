#ifndef WT32SC01DISPLAY_H
#define WT32SC01DISPLAY_H

#include <Arduino.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

// Classe de configuration pour WT32-SC01 Plus
// Configuration officielle du projet SubCoderHUN
class WT32SC01_LGFX : public lgfx::LGFX_Device
{
  lgfx::Panel_ST7796 _panel_instance;
  lgfx::Bus_Parallel8 _bus_instance;
  lgfx::Light_PWM _light_instance;
  lgfx::Touch_FT5x06 _touch_instance;

public:
  WT32SC01_LGFX(void);
};

// Classe wrapper pour faciliter l'utilisation
class WT32SC01Display {
private:
  WT32SC01_LGFX* _tft;
  
public:
  // Constructeur
  WT32SC01Display();
  
  // Méthodes d'initialisation
  bool begin();
  void setBrightness(uint8_t brightness);
  void setRotation(uint8_t rotation);
  
  // Méthodes d'affichage de base
  void fillScreen(uint16_t color);
  void fillRect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t color);
  void drawRect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t color);
  void setTextColor(uint16_t color, uint16_t bg_color = 0x0000);
  void setTextSize(uint8_t size);
  void drawString(const char* text, int32_t x, int32_t y);
  
  // Méthodes tactiles
  bool getTouch(uint16_t* x, uint16_t* y);
  
  // Méthodes utilitaires spécialisées
  void drawButton(int x, int y, int w, int h, uint16_t color, const char* text, uint16_t textColor);
  bool isPointInButton(int px, int py, int bx, int by, int bw, int bh);
  
  // Test de couleurs
  void displayColorTest();
  bool waitForTouch();
  
  // Accès direct à l'objet TFT pour fonctions avancées
  WT32SC01_LGFX* getTFT() { return _tft; }
};

// Couleurs RGB565 prédéfinies en français
namespace WT32SC01_Couleurs {
  const uint16_t NOIR     = 0x0000;
  const uint16_t BLANC    = 0xFFFF;
  const uint16_t ROUGE    = 0xF800;
  const uint16_t VERT     = 0x07E0;
  const uint16_t BLEU     = 0x001F;
  const uint16_t JAUNE    = 0xFFE0;
  const uint16_t MAGENTA  = 0xF81F;
  const uint16_t CYAN     = 0x07FF;
  const uint16_t ORANGE   = 0xFD20;
  const uint16_t GRIS     = 0x7BEF;
}

#endif // WT32SC01DISPLAY_H