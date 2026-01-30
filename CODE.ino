/*
 * Kode Robot Pengejar Cahaya (Light Follower)
 * Menggunakan Arduino Uno, Driver Motor L298N, dan 2 Sensor LDR.
 * 
 * Deskripsi:
 * Robot akan bergerak mengikuti sumber cahaya terkuat.
 * - Jika cahaya lebih terang di kiri, robot akan belok kiri.
 * - Jika cahaya lebih terang di kanan, robot akan belok kanan.
 * - Jika cahaya seimbang di depan, robot akan maju lurus.
 * - Jika tidak ada cahaya (gelap), robot akan berhenti.
 */

// --- Definisi Pin untuk Motor Kanan ---
#define ENA 11 // Speed Control (PWM)
#define IN1 7  // Direction Control 1
#define IN2 8  // Direction Control 2

// --- Definisi Pin untuk Motor Kiri ---
#define ENB 6  // Speed Control (PWM)
#define IN3 2  // Direction Control 1
#define IN4 4 // Direction Control 2

// --- Definisi Pin untuk Sensor LDR ---
#define LDR_KIRI A0 // Sensor LDR sebelah kiri
#define LDR_KANAN A1 // Sensor LDR sebelah kanan

// --- Pengaturan ---
int kecepatanDasar = 150; // Kecepatan dasar motor (0-255). Sesuaikan jika perlu.
int toleransi = 50;      // Toleransi perbedaan nilai sensor untuk bergerak lurus.
int BatasGelap = 400; // Nilai sensor yang dianggap gelap. Sesuaikan dengan kondisi cahaya ruangan Anda.
                    
void setup() {
  // Atur semua pin motor sebagai OUTPUT
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Mulai komunikasi serial untuk debugging (opsional)
  Serial.begin(9600);
}

void loop() {
  // Baca nilai dari kedua sensor LDR
  int nilaiLDRKiri = analogRead(LDR_KIRI);
  int nilaiLDRKanan = analogRead(LDR_KANAN);

  // Tampilkan nilai sensor ke Serial Monitor untuk kalibrasi/debugging
  Serial.print("Kiri: ");
  Serial.print(nilaiLDRKiri);
  Serial.print(" | Kanan: ");
  Serial.println(nilaiLDRKanan);



  // Logika Pengambilan Keputusan
  // Kondisi 1: Gelap, robot berhenti
  if (nilaiLDRKiri > BatasGelap && nilaiLDRKanan > BatasGelap ) {
    berhenti();
    Serial.println("Berhenti (Gelap)");
  }
  // Kondisi 2: Cahaya lebih terang di KIRI, belok kiri
  else if (nilaiLDRKiri < nilaiLDRKanan - toleransi) {
    belokKiri();
    Serial.println("Belok Kiri");
  }
  // Kondisi 3: Cahaya lebih terang di KANAN, belok kanan
  else if (nilaiLDRKanan < nilaiLDRKiri - toleransi) {
    belokKanan();
    Serial.println("Belok Kanan");
  }
  // Kondisi 4: Cahaya seimbang di depan, maju lurus
  else {
    maju();
    Serial.println("Maju");
  }

  delay(300); // Beri jeda singkat agar tidak terlalu reaktif
}

// --- Fungsi-fungsi untuk Mengontrol Gerakan Robot ---

void berhenti() {
  // Matikan kedua motor
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);

  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, 0);
}

void maju() {
  // Motor Kanan maju
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  analogWrite(ENA, kecepatanDasar);

  // Motor Kiri maju
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENB, kecepatanDasar);
}

void belokKanan() {
  // Motor Kanan berhenti/melambat
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, 0);

  // Motor Kiri maju (untuk memutar robot ke kanan)
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, kecepatanDasar);
}

void belokKiri() {
  // Motor Kanan maju (untuk memutar robot ke kiri)
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  analogWrite(ENA, kecepatanDasar);

  // Motor Kiri berhenti/melambat
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENB, 0);
}




