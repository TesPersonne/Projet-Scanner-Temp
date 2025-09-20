import processing.serial.*;

// Configuration
Serial myPort;
int numZones = 8;  // Nombre de zones (lignes)
int numRows = 90;  // Nombre de colonnes (correspondant à l'angle balayé)
float[][] temperatures = new float[numRows][numZones]; // Grille des températures
int currentRow = 0;  // Ligne actuelle où stocker les données
float minTemp = 15;  // Température minimale pour l'échelle
float maxTemp = 40;  // Température maximale pour l'échelle

void setup() {
  size(1600, 800); // Agrandir la fenêtre (par exemple 800 pixels en largeur)
  String portName = Serial.list()[1]; // Choisir le port série approprié
  println("Port série utilisé : " + portName);
  myPort = new Serial(this, portName, 115200);
}

void draw() {
  background(0);
  noStroke();

  // Calcul des dimensions des cellules
float cellWidth = (float) width / numRows;
  float cellHeight = (float) height / numZones;

  // Dessiner la grille de couleurs
  for (int col = 0; col < numRows; col++) {
      for (int row = 0; row < numZones; row++) {
      float temp = temperatures[col][row];
      float normalizedTemp = map(temp, minTemp, maxTemp, 0, 1);

      // Gradient amélioré : mélange bleu, vert, jaune, rouge
      int colorValue = getGradientColor(normalizedTemp);
      fill(colorValue);

      // Orientation verticale : inverser colonnes et lignes
      rect(col * cellWidth, row * cellHeight, cellWidth, cellHeight);
    }
  }
}

// Fonction pour obtenir une couleur dégradée
int getGradientColor(float normalizedTemp) {
  if (normalizedTemp < 0.25) {
    // Bleu à vert
    return lerpColor(color(0, 0, 255), color(0, 255, 0), normalizedTemp * 4);
  } else if (normalizedTemp < 0.5) {
    // Vert à jaune
    return lerpColor(color(0, 255, 0), color(255, 255, 0), (normalizedTemp - 0.25) * 4);
  } else if (normalizedTemp < 0.75) {
    // Jaune à orange
    return lerpColor(color(255, 255, 0), color(255, 165, 0), (normalizedTemp - 0.5) * 4);
  } else {
    // Orange à rouge
    return lerpColor(color(255, 165, 0), color(255, 0, 0), (normalizedTemp - 0.75) * 4);
  }
}

// Fonction appelée lorsqu'il y a des données disponibles sur le port série
void serialEvent(Serial p) {
  String data = myPort.readStringUntil('\n');
  if (data != null) {
    data = trim(data);
    String[] tempValues = split(data, ',');

    // Assurez-vous que les données reçues correspondent au nombre de zones
    if (tempValues.length == numZones) {
      // Enregistrer les données dans la ligne actuelle
      for (int i = 0; i < tempValues.length; i++) {
        temperatures[currentRow][i] = float(tempValues[i]);
      }
      currentRow = (currentRow + 1) % numRows; // Passer à la ligne suivante, avec retour en haut si plein
    }
  }
}

