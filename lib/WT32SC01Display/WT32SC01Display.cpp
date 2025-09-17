#include "WT32SC01Display.h"

// Configuration de la classe LGFX (SubCoderHUN officiel)
WT32SC01_LGFX::WT32SC01_LGFX(void) {
  // Configuration du bus parallèle 8-bit
  {
    auto cfg = _bus_instance.config();
    cfg.freq_write = 40000000; // 40MHz comme l'original
    cfg.pin_wr = 47;
    cfg.pin_rd = -1;
    cfg.pin_rs = 0;
    cfg.pin_d0 = 9;
    cfg.pin_d1 = 46;
    cfg.pin_d2 = 3;
    cfg.pin_d3 = 8;
    cfg.pin_d4 = 18;
    cfg.pin_d5 = 17;
    cfg.pin_d6 = 16;
    cfg.pin_d7 = 15;
    _bus_instance.config(cfg);
    _panel_instance.setBus(&_bus_instance);
  }

  // Configuration du panneau ST7796
  {
    auto cfg = _panel_instance.config();
    cfg.pin_cs = -1;
    cfg.pin_rst = 4;
    cfg.pin_busy = -1;
    cfg.memory_width = 320;
    cfg.memory_height = 480;
    cfg.panel_width = 320;
    cfg.panel_height = 480;
    cfg.offset_x = 0;
    cfg.offset_y = 0;
    cfg.offset_rotation = 0;
    cfg.dummy_read_pixel = 8;
    cfg.dummy_read_bits = 1;
    cfg.readable = true;
    cfg.invert = true;   // ESSENTIEL pour les bonnes couleurs
    cfg.rgb_order = false;  // Configuration d'origine
    cfg.dlen_16bit = false;
    cfg.bus_shared = true;
    _panel_instance.config(cfg);
  }

  // Configuration du rétroéclairage
  {
    auto cfg = _light_instance.config();
    cfg.pin_bl = 45;
    cfg.invert = false;
    cfg.freq = 44100;
    cfg.pwm_channel = 7;
    _light_instance.config(cfg);
    _panel_instance.setLight(&_light_instance);
  }

  // Configuration du tactile FT5x06
  {
    auto cfg = _touch_instance.config();
    cfg.i2c_port = 1;
    cfg.i2c_addr = 0x38;
    cfg.pin_sda = 6;
    cfg.pin_scl = 5;
    cfg.freq = 400000;
    cfg.x_min = 0;
    cfg.x_max = 320;
    cfg.y_min = 0;
    cfg.y_max = 480;
    _touch_instance.config(cfg);
    _panel_instance.setTouch(&_touch_instance);
  }

  setPanel(&_panel_instance);
}

// Implémentation de la classe WT32SC01Display
WT32SC01Display::WT32SC01Display() {
  _tft = new WT32SC01_LGFX();
}

bool WT32SC01Display::begin() {
  _tft->begin();
  return true;
}

void WT32SC01Display::setBrightness(uint8_t brightness) {
  _tft->setBrightness(brightness);
}

void WT32SC01Display::setRotation(uint8_t rotation) {
  _tft->setRotation(rotation);
}

void WT32SC01Display::fillScreen(uint16_t color) {
  _tft->fillScreen(color);
}

void WT32SC01Display::fillRect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t color) {
  _tft->fillRect(x, y, w, h, color);
}

void WT32SC01Display::drawRect(int32_t x, int32_t y, int32_t w, int32_t h, uint16_t color) {
  _tft->drawRect(x, y, w, h, color);
}

void WT32SC01Display::setTextColor(uint16_t color, uint16_t bg_color) {
  _tft->setTextColor(color, bg_color);
}

void WT32SC01Display::setTextSize(uint8_t size) {
  _tft->setTextSize(size);
}

void WT32SC01Display::drawString(const char* text, int32_t x, int32_t y) {
  _tft->drawString(text, x, y);
}

bool WT32SC01Display::getTouch(uint16_t* x, uint16_t* y) {
  return _tft->getTouch(x, y);
}

// Fonction pour dessiner un bouton avec couleurs uint16_t directes
void WT32SC01Display::drawButton(int x, int y, int w, int h, uint16_t color, const char* text, uint16_t textColor) {
  // Dessiner le rectangle du bouton avec la couleur directe
  _tft->fillRect(x, y, w, h, color);
  
  // Dessiner une bordure pour délimiter le bouton
  _tft->drawRect(x, y, w, h, WT32SC01_Couleurs::BLANC);
  
  // Configurer le texte avec couleurs directes
  _tft->setTextColor(textColor, color);
  _tft->setTextSize(2);
  
  // Centrer le texte
  int textWidth = strlen(text) * 12;  // 12 pixels par caractère en taille 2
  int textHeight = 16;                // 16 pixels de hauteur en taille 2
  int textX = x + (w - textWidth) / 2;
  int textY = y + (h - textHeight) / 2;
  
  // Dessiner le texte centré
  _tft->drawString(text, textX, textY);
}

// Fonction pour vérifier si un point est dans le bouton
bool WT32SC01Display::isPointInButton(int px, int py, int bx, int by, int bw, int bh) {
  return (px >= bx && px <= bx + bw && py >= by && py <= by + bh);
}

// Test complet de couleurs RGB565
void WT32SC01Display::displayColorTest() {
  _tft->fillScreen(WT32SC01_Couleurs::NOIR);
  
  // Ligne 1: Couleurs primaires RGB
  _tft->fillRect(20, 20, 50, 50, 0xF800);     // Rouge pur
  _tft->fillRect(80, 20, 50, 50, 0x07E0);     // Vert pur
  _tft->fillRect(140, 20, 50, 50, 0x001F);    // Bleu pur
  _tft->fillRect(200, 20, 50, 50, 0xFFFF);    // Blanc pur
  _tft->fillRect(260, 20, 50, 50, 0x0000);    // Noir
  _tft->fillRect(320, 20, 50, 50, 0x7BEF);    // Gris moyen
  _tft->fillRect(380, 20, 50, 50, 0xC618);    // Gris foncé
  
  // Ligne 2: Couleurs secondaires
  _tft->fillRect(20, 80, 50, 50, 0xFFE0);     // Jaune
  _tft->fillRect(80, 80, 50, 50, 0xF81F);     // Magenta
  _tft->fillRect(140, 80, 50, 50, 0x07FF);    // Cyan
  _tft->fillRect(200, 80, 50, 50, 0xFD20);    // Orange
  _tft->fillRect(260, 80, 50, 50, 0x8010);    // Violet foncé
  _tft->fillRect(320, 80, 50, 50, 0x05E0);    // Vert foncé
  _tft->fillRect(380, 80, 50, 50, 0x001D);    // Bleu foncé
  
  // Ligne 3: Nuances de rouge
  _tft->fillRect(20, 140, 50, 50, 0xF800);    // Rouge pur
  _tft->fillRect(80, 140, 50, 50, 0xE000);    // Rouge moyen
  _tft->fillRect(140, 140, 50, 50, 0xC000);   // Rouge sombre
  _tft->fillRect(200, 140, 50, 50, 0x8000);   // Rouge très sombre
  _tft->fillRect(260, 140, 50, 50, 0xF8E7);   // Rose clair
  _tft->fillRect(320, 140, 50, 50, 0xF99E);   // Rose
  _tft->fillRect(380, 140, 50, 50, 0xFB56);   // Saumon
  
  // Ligne 4: Nuances de vert
  _tft->fillRect(20, 200, 50, 50, 0x07E0);    // Vert pur
  _tft->fillRect(80, 200, 50, 50, 0x0600);    // Vert moyen
  _tft->fillRect(140, 200, 50, 50, 0x0400);   // Vert sombre
  _tft->fillRect(200, 200, 50, 50, 0x0200);   // Vert très sombre
  _tft->fillRect(260, 200, 50, 50, 0x87F0);   // Vert clair
  _tft->fillRect(320, 200, 50, 50, 0x4FE0);   // Vert lime
  _tft->fillRect(380, 200, 50, 50, 0x2589);   // Vert olive
  
  // Ligne 5: Nuances de bleu
  _tft->fillRect(20, 260, 50, 50, 0x001F);    // Bleu pur
  _tft->fillRect(80, 260, 50, 50, 0x0018);    // Bleu moyen
  _tft->fillRect(140, 260, 50, 50, 0x0010);   // Bleu sombre
  _tft->fillRect(200, 260, 50, 50, 0x0008);   // Bleu très sombre
  _tft->fillRect(260, 260, 50, 50, 0x867F);   // Bleu clair
  _tft->fillRect(320, 260, 50, 50, 0x3C1F);   // Bleu azur
  _tft->fillRect(380, 260, 50, 50, 0x1015);   // Bleu marine
  
  // Texte descriptif
  _tft->setTextColor(WT32SC01_Couleurs::CYAN, WT32SC01_Couleurs::NOIR);
  _tft->setTextSize(1);
  _tft->drawString("Primaires", 20, 5);
  _tft->drawString("Secondaires", 20, 65);
  _tft->drawString("Rouges", 20, 125);
  _tft->drawString("Verts", 20, 185);
  _tft->drawString("Bleus", 20, 245);
  
  _tft->setTextColor(WT32SC01_Couleurs::BLANC, WT32SC01_Couleurs::NOIR);
  _tft->setTextSize(2);
  _tft->drawString("Test Palette RGB565 Complete", 50, 290);
}

// Attendre un appui tactile
bool WT32SC01Display::waitForTouch() {
  uint16_t touch_x, touch_y;
  bool waiting_for_touch = true;
  
  while (waiting_for_touch) {
    if (_tft->getTouch(&touch_x, &touch_y)) {
      // Touch détecté - sortir du test
      waiting_for_touch = false;
      
      // Petit délai pour éviter le double touch
      delay(500);
      return true;
    }
    delay(50);  // Petit délai pour éviter de surcharger le processeur
  }
  
  return false;
}