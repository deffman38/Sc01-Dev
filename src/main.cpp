
#include <Arduino.h>
#include "WT32SC01Display.h"

// Variables globales pour le bouton
bool button_pressed = false;
int button_x = 190, button_y = 110, button_w = 100, button_h = 100;

// Instance de l'écran WT32-SC01 Plus
WT32SC01Display display;

void setup() 
{
  // Initialisation de l'écran avec la bibliothèque
  display.begin();
  display.setRotation(1); // Mode paysage pour affichage 480x320
  display.setBrightness(250);
  display.fillScreen(WT32SC01_Couleurs::NOIR);
  
  // Test complet de couleurs avec la bibliothèque
  delay(1000);
  display.displayColorTest();
  
  // Attendre un appui tactile pour continuer
  display.waitForTouch();

  // Interface TFT simple
  display.fillScreen(WT32SC01_Couleurs::NOIR);
  
  // Texte de bienvenue
  display.setTextColor(WT32SC01_Couleurs::BLANC, WT32SC01_Couleurs::NOIR);
  display.setTextSize(2);
  display.drawString("Bienvenue sur WT32-SC01 Plus!", 50, 20);
  
  // Dessiner le bouton initial (bleu, texte blanc)
  display.drawButton(button_x, button_y, button_w, button_h, WT32SC01_Couleurs::BLEU, "TOUCH", WT32SC01_Couleurs::BLANC);
}

void loop() 
{
  // Détection d'appui sur le carré avec la bibliothèque
  uint16_t x, y;
  bool is_touching = display.getTouch(&x, &y);
  
  if (is_touching) {
    // Vérifier si le touch est dans la zone du bouton
    bool touch_in_button = display.isPointInButton(x, y, button_x, button_y, button_w, button_h);
    
    if (touch_in_button && !button_pressed) {
      // Appui détecté - changer en rouge franc
      display.drawButton(button_x, button_y, button_w, button_h, WT32SC01_Couleurs::ROUGE, "TOUCH", WT32SC01_Couleurs::BLANC);
      button_pressed = true;
    }
  } else {
    if (button_pressed) {
      // Relâchement détecté - changer en bleu
      display.drawButton(button_x, button_y, button_w, button_h, WT32SC01_Couleurs::BLEU, "TOUCH", WT32SC01_Couleurs::BLANC);
      button_pressed = false;
    }
  }
  
  delay(5);
}

