
#include "carMotors.h"                      // Inclut la bibliothèque pour contrôler les moteurs du robot
#include <FastLED.h>                        // Inclut la bibliothèque pour contrôler la LED RGB

#define PIN_RBGLED 4                        // Définit la broche numéro 4 pour la LED RGB
#define NUM_LEDS 1                          // Indique qu’il y a une seule LED

#define LEFT_SENSOR_PIN A0                  // Définit la broche A0 pour le capteur gauche
#define CENTER_SENSOR_PIN A1                // Définit la broche A1 pour le capteur central
#define RIGHT_SENSOR_PIN A2                 // Définit la broche A2 pour le capteur droit

#define THRESHOLD 700                       // Seuil pour distinguer noir/blanc avec les capteurs


CarMotors engine;                           // Crée un objet moteur nommé engine
CRGB leds[NUM_LEDS];                        // Crée un tableau pour gérer la LED RGB

bool isGreen = false;                       // Variable qui indique si la LED est verte (autorisation de départ)
int intersectionCount = 0;                  // Compteur du nombre d’intersections détectées

bool intersectionDetected = false;          // Indique si une intersection a déjà été comptée
int intersectionCheckCount = 0;             // Compteur pour confirmer une intersection
const int INTERSECTION_CONFIRM_COUNT = 5;   // Nombre de lectures nécessaires pour valider une intersection

void setup() {                              // Fonction setup exécutée une seule fois au démarrage

  pinMode(LEFT_SENSOR_PIN, INPUT);          // Configure le capteur gauche en entrée
  pinMode(CENTER_SENSOR_PIN, INPUT);        // Configure le capteur central en entrée
  pinMode(RIGHT_SENSOR_PIN, INPUT);         // Configure le capteur droit en entrée

  engine.init(95);                          // Initialise les moteurs avec une vitesse de base de 95

  FastLED.addLeds<NEOPIXEL, PIN_RBGLED>(leds, NUM_LEDS); // Initialise la LED RGB
  FastLED.setBrightness(55);               // Définit la luminosité de la LED

  leds[0] = CRGB::Red;                     // Met la LED en rouge
  FastLED.show();                          // Applique la couleur à la LED
  delay(1000);                             // Attend 1 seconde

  leds[0] = CRGB::Orange;                  // Met la LED en orange
  FastLED.show();                          // Applique la couleur
  delay(1000);                             // Attend 1 seconde

  leds[0] = CRGB::Green;                   // Met la LED en vert
  FastLED.show();                          // Applique la couleur
  delay(1000);                             // Attend 1 seconde

  if (leds[0] == CRGB::Green) {            // Vérifie si la LED est verte
    isGreen = true;                        // Autorise le robot à démarrer
  }                               
}

void loop() {                              // Fonction loop qui se répéte en boucle
  if (isGreen) {                           // Si la Led est verte
    suivreLigne();                         //Appelle la fonction de suivi de ligne
  }
}

void suivreLigne() {                       //Fonction suivreLigne
  bool leftSensor = analogRead(LEFT_SENSOR_PIN) > THRESHOLD;      // Lecture du capteur gauche
  bool centerSensor = analogRead(CENTER_SENSOR_PIN) > THRESHOLD;  // Lecture du capteur central
  bool rightSensor = analogRead(RIGHT_SENSOR_PIN) > THRESHOLD;    // Lecture du capteur droit

  if (centerSensor && leftSensor && rightSensor) {                // Si les 3 capteurs détectent la ligne noire
    intersectionCheckCount++;                                     // intersectionCheckcounte augmentee de +1
    if (intersectionCheckCount >= INTERSECTION_CONFIRM_COUNT && !intersectionDetected) {    // Si l’intersection est confirmée
      intersectionCount++;                                                                  // Incrémente le nombre d’intersections
      intersectionDetected = true;                                                          // Empêche le double comptage
      delay(150);                                                                           // Petite pause pour stabiliser
      changerCouleurLED(intersectionCount);                                                 // Change la couleur de la LED

      if (intersectionCount == 7) {                                                         // Si c’est la 7ᵉ intersection
        leds[0] = CRGB::Yellow;                                                             // Met la LED en jaune
        FastLED.show();                                                                     // Applique la couleur
        reculer();                                                                          // Fait reculer légèrement le robot
         engine.stop();                                                                     // Arrête les moteurs
        while (true);                                                                       // Bloque le programme définitivement
      }
    }

} else {
  if (!centerSensor) {                                                              // Si le capteur central quitte la ligne
    intersectionDetected = false;                                                   // Réarme la détection
   intersectionCheckCount = 0;                                                      // Réinitialise le compteur
  }
    if (centerSensor && !leftSensor && !rightSensor) {                           // Ligne centrée
      engine.goForward();
    } else if (centerSensor && leftSensor && !rightSensor) {                     // Ligne à gauche
      engine.drive(0.0, 1.0);
    } else if (centerSensor && rightSensor && !leftSensor) {                     // Ligne à droite
      engine.drive(1.0, 0.0);
    } else if (!centerSensor && leftSensor && !rightSensor) {                    // Ligne très à gauche
      engine.drive(0.0, 1.0);
    } else if (!centerSensor && rightSensor && !leftSensor) {                    // Ligne très à droite
      engine.drive(1.0, 0.0);
    } else if (!centerSensor && !leftSensor && !rightSensor) {                   // Ligne perdue
      engine.stop();
    }
  }
}

void changerCouleurLED(int intersectionCount) {   // Fonction pour changer la couleur de la LED
  if (intersectionCount == 1 || intersectionCount == 2) {        // intersection 1 et 2
    leds[0] = CRGB::Green;        // LED verte
  }
  else if (intersectionCount == 3 || intersectionCount == 4) {   // intersection 1 et 2
    leds[0] = CRGB::Blue;         // LED bleu
  }
  else if (intersectionCount == 5 || intersectionCount == 6) {   // intersection 1 et 2
    leds[0] = CRGB::Orange;       // LED orange
  }

  FastLED.show();  // Applique la couleur

}


void reculer() {                   // Fonction pour faire reculer le robot
  engine.drive(-0.1, -0.1);        // Fait reculer lentement les deux moteurs
  delay(100);                      // Attend 100 ms
  engine.stop();                   // Arrête les moteurs
}