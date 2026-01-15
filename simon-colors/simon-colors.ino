int pbg = 12;
int pby = 2;
int pbb = 3;
int pbr = 4;

int green = 5;
int yellow = 6;
int blue = 7;
int red = 8;

int buzzer = 9;

int tone_g = 329;
int tone_r = 261;
int tone_b = 392;
int tone_y = 523;

char colorSeq[32];
int seq_len = 0;

const unsigned long debounceDelay = 50;

void setup() {
  Serial.begin(9600);
  pinMode(pbg, INPUT_PULLUP);
  pinMode(pby, INPUT_PULLUP);
  pinMode(pbb, INPUT_PULLUP);
  pinMode(pbr, INPUT_PULLUP);
  pinMode(green, OUTPUT);
  pinMode(yellow, OUTPUT);
  pinMode(blue, OUTPUT);
  pinMode(red, OUTPUT);

  pinMode(buzzer, OUTPUT);
  for (int i = 0; i < 32; i++) colorSeq[i] = 'x';
  randomSeed(analogRead(A0));
  flashAll(2, 120);
}

void playColor(char c) {
  int ledPin = -1;
  int freq = 0;
  switch (c) {
    case 'g': ledPin = green; freq = tone_g; break;
    case 'r': ledPin = red;   freq = tone_r; break;
    case 'b': ledPin = blue;  freq = tone_b; break;
    case 'y': ledPin = yellow;freq = tone_y; break;
    default: return;
  }

  digitalWrite(ledPin, HIGH);
  tone(buzzer, freq);
  delay(350);
  digitalWrite(ledPin, LOW);
  noTone(buzzer);
  delay(120);
}

char readButtonsDebounced() {
  if (digitalRead(pbg) == LOW) {
    delay(debounceDelay);
    if (digitalRead(pbg) == LOW) return 'g';
  }
  if (digitalRead(pby) == LOW) {
    delay(debounceDelay);
    if (digitalRead(pby) == LOW) return 'y';
  }
  if (digitalRead(pbb) == LOW) {
    delay(debounceDelay);
    if (digitalRead(pbb) == LOW) return 'b';
  }
  if (digitalRead(pbr) == LOW) {
    delay(debounceDelay);
    if (digitalRead(pbr) == LOW) return 'r';
  }
  return 'x';
}

char getUserInput() {
  char c = 'x';
  while (true) {
    c = readButtonsDebounced();
    if (c != 'x') break;
  }
  playColor(c);
  bool stillPressed = true;
  unsigned long timeoutStart = millis();
  while (stillPressed) {
    switch (c) {
      case 'g': stillPressed = (digitalRead(pbg) == LOW); break;
      case 'y': stillPressed = (digitalRead(pby) == LOW); break;
      case 'b': stillPressed = (digitalRead(pbb) == LOW); break;
      case 'r': stillPressed = (digitalRead(pbr) == LOW); break;
    }
    delay(10);
    if (millis() - timeoutStart > 2000) break;
  }
  delay(80);
  return c;
}

void flashAll(int times, int msDelay) {
  for (int i = 0; i < times; i++) {
    digitalWrite(green, HIGH);
    digitalWrite(yellow, HIGH);
    digitalWrite(blue, HIGH);
    digitalWrite(red, HIGH);
    tone(buzzer, 500);
    delay(msDelay);
    digitalWrite(green, LOW);
    digitalWrite(yellow, LOW);
    digitalWrite(blue, LOW);
    digitalWrite(red, LOW);
    noTone(buzzer);
    delay(120);
  }
}

void loseAnimation() {
  int freqs[] = {700, 550, 400, 250};
  for (int k = 0; k < 4; k++) {
    tone(buzzer, freqs[k]);
    digitalWrite(red, HIGH);
    digitalWrite(yellow, HIGH);
    digitalWrite(green, LOW);
    digitalWrite(blue, LOW);
    delay(150);
    digitalWrite(red, LOW);
    digitalWrite(yellow, LOW);
    digitalWrite(green, HIGH);
    digitalWrite(blue, HIGH);
    noTone(buzzer);
    delay(100);
  }
  flashAll(2, 100);
}

char randomColor() {
  int x = random(4);
  if (x == 0) return 'g';
  if (x == 1) return 'y';
  if (x == 2) return 'b';
  return 'r';
}

void loop() {
  if (seq_len >= 32) {
    flashAll(4, 80);
    seq_len = 0;
    for (int i = 0; i < 32; i++) colorSeq[i] = 'x';
    delay(300);
  }

  colorSeq[seq_len] = randomColor();
  seq_len++;
  Serial.print("New seq length: "); Serial.println(seq_len);
  delay(400);

  for (int i = 0; i < seq_len; i++) {
    playColor(colorSeq[i]);
  }

  for (int i = 0; i < seq_len; i++) {
    char user = getUserInput();
    Serial.print("User pressed: "); Serial.println(user);
    if (user != colorSeq[i]) {
      Serial.println("Wrong! Game over.");
      loseAnimation();
      seq_len = 0;
      for (int j = 0; j < 32; j++) colorSeq[j] = 'x';
      delay(700);
    }
  }

  tone(buzzer, 900);
  delay(120);
  noTone(buzzer);
  delay(250);
}
