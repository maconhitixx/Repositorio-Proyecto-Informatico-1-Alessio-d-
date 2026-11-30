#define NOTE_A3  220
#define NOTE_C4  262
#define NOTE_E4  330
#define NOTE_F4  349
#define NOTE_G4  392
#define NOTE_A4  440
#define NOTE_B4  494
#define NOTE_C5  523
#define NOTE_D5  587
 

const int BUZZER_PIN = 8;                
const int TEMPO = 100;                   
const int PAUSA_ENTRE_REPETICIONES = 3;  
const int CUADRITOS_POR_REDONDA = 32;    
 

const int notas[]   = {NOTE_C4, NOTE_E4, NOTE_G4, NOTE_E4, NOTE_C4, NOTE_E4, NOTE_G4, NOTE_E4, NOTE_A3, NOTE_C4, NOTE_E4, NOTE_C4, NOTE_A3, NOTE_C4, NOTE_E4, NOTE_C4, NOTE_F4, NOTE_A4, NOTE_C5, NOTE_A4, NOTE_F4, NOTE_A4, NOTE_C5, NOTE_A4, NOTE_G4, NOTE_B4, NOTE_D5, NOTE_B4, NOTE_G4, 0,       NOTE_C4, NOTE_E4, NOTE_G4, NOTE_E4, NOTE_C4, NOTE_E4, NOTE_G4, NOTE_E4, NOTE_F4, NOTE_A4, NOTE_C5, NOTE_A4, NOTE_F4, NOTE_A4, NOTE_C5, NOTE_A4, NOTE_G4, NOTE_B4, NOTE_D5, NOTE_B4, NOTE_G4, NOTE_B4, NOTE_D5, NOTE_B4, NOTE_C4, NOTE_E4, NOTE_C4  };
const int figuras[] = {16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      8,       -8,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      16,      8,       8,       4        };
 

void playNote(int note, int duration);
void playMelody(const int notes[], const int figures[], int length);
void pauseBetweenLoops(int seconds);
int cuadritosToDuration(int cuadritos);
 
void setup() {
  pinMode(BUZZER_PIN, OUTPUT);
}
 
void loop() {
  int length = sizeof(notas) / sizeof(notas[0]);  
  playMelody(notas, figuras, length);             
  pauseBetweenLoops(PAUSA_ENTRE_REPETICIONES);    
}
 

void playNote(int note, int duration) {
  tone(BUZZER_PIN, note, (duration * 9) / 10);
  delay(duration);
  noTone(BUZZER_PIN);
}
 

void playMelody(const int notes[], const int figures[], int length) {
  for (int i = 0; i < length; i++) {
   
    int cuadritos = 64 / abs(figures[i]);
    int duration = cuadritosToDuration(cuadritos);
 
    if (notes[i] == 0) {
      delay(duration);               
    } else {
      playNote(notes[i], duration);  
    }
  }
}

void pauseBetweenLoops(int seconds) {
  noTone(BUZZER_PIN);
  delay(seconds * 1000L);
}
 

int cuadritosToDuration(int cuadritos) {
  long duracionRedonda = (60000L * 4) / TEMPO;
  return (int)((duracionRedonda * cuadritos) / CUADRITOS_POR_REDONDA);
}