#include <esp_now.h>
#include <WiFi.h>

// Struktur data yang diterima
typedef struct struct_message {
  float temperature;
  float humidity;
} struct_message;

// Membuat instance untuk data dari 3 perangkat
struct_message data_node1; // Data dari ESP8266 (generic)
struct_message data_node2; // Data dari ESP8266 (1)
struct_message data_node3; // Data dari ESP8266 (2)

// MAC address dari ketiga perangkat ESP8266
uint8_t mac_node1[] = {0xC8, 0xC9, 0xA3, 0x13, 0x0C, 0xC0}; // ESP8266 (generic)
uint8_t mac_node2[] = {0xC8, 0xC9, 0xA3, 0x5B, 0xE0, 0xB3}; // ESP8266 (1)
uint8_t mac_node3[] = {0x24, 0xD7, 0xEB, 0xC6, 0xE3, 0xD3}; // ESP8266 (2)

// Variabel untuk menyimpan waktu terakhir data diterima
unsigned long last_received_device1 = 0;
unsigned long last_received_device2 = 0;
unsigned long last_received_device3 = 0;

// Callback saat data diterima
void cb_terima(const esp_now_recv_info *info, const uint8_t *incomingData, int len) {
  // Menampilkan informasi tentang data yang diterima
  Serial.print("Data diterima. Ukuran data: ");
  Serial.print(len);
  Serial.println(" byte");

  // Menentukan perangkat mana yang mengirim data berdasarkan MAC address
  if (memcmp(info->src_addr, mac_node1, 6) == 0) {
    memcpy(&data_node1, incomingData, sizeof(data_node1));
    last_received_device1 = millis(); // Update waktu terakhir data diterima
    Serial.println("Data diterima dari ESP8266 (generic)");
  } else if (memcmp(info->src_addr, mac_node2, 6) == 0) {
    memcpy(&data_node2, incomingData, sizeof(data_node2));
    last_received_device2 = millis(); // Update waktu terakhir data diterima
    Serial.println("Data diterima dari ESP8266 (1)");
  } else if (memcmp(info->src_addr, mac_node3, 6) == 0) {
    memcpy(&data_node3, incomingData, sizeof(data_node3));
    last_received_device3 = millis(); // Update waktu terakhir data diterima
    Serial.println("Data diterima dari ESP8266 (2)");
  }

  // Menampilkan data yang diterima
  Serial.println("Data dari ESP8266 (generic):");
  Serial.print("Suhu: ");
  Serial.print(data_node1.temperature);
  Serial.print(" *C, Kelembaban: ");
  Serial.println(data_node1.humidity);

  Serial.println("Data dari ESP8266 (1):");
  Serial.print("Suhu: ");
  Serial.print(data_node2.temperature);
  Serial.print(" *C, Kelembaban: ");
  Serial.println(data_node2.humidity);

  Serial.println("Data dari ESP8266 (2):");
  Serial.print("Suhu: ");
  Serial.print(data_node3.temperature);
  Serial.print(" *C, Kelembaban: ");
  Serial.println(data_node3.humidity);

  // Menampilkan ukuran struktur data
  Serial.print("Ukuran struktur data: ");
  Serial.print(sizeof(struct_message));
  Serial.println(" byte");
  Serial.println("-----------------------------------");
  Serial.println(" ");
}

void setup() {
  Serial.begin(115200);

  // Mengatur ESP32 ke mode station
  WiFi.mode(WIFI_STA);

  // Inisialisasi ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("Gagal Inisialisasi ESP-NOW");
    return;
  }

  // Mendaftarkan fungsi callback
  esp_now_register_recv_cb(cb_terima);
}

void loop() {
  unsigned long current_time = millis();

  // Memeriksa apakah perangkat 1 tidak mengirim data selama 5 detik
  if (current_time - last_received_device1 > 5000) {
    Serial.println("Peringatan: ESP8266 (generic) tidak mengirim data selama 5 detik!");
    last_received_device1 = current_time; // Reset waktu untuk menghindari spam pesan
  }

  // Memeriksa apakah perangkat 2 tidak mengirim data selama 5 detik
  if (current_time - last_received_device2 > 5000) {
    Serial.println("Peringatan: ESP8266 (1) tidak mengirim data selama 5 detik!");
    last_received_device2 = current_time; // Reset waktu untuk menghindari spam pesan
  }

  // Memeriksa apakah perangkat 3 tidak mengirim data selama 5 detik
  if (current_time - last_received_device3 > 5000) {
    Serial.println("Peringatan: ESP8266 (2) tidak mengirim data selama 5 detik!");
    last_received_device3 = current_time; // Reset waktu untuk menghindari spam pesan
  }

  // Jeda untuk mengurangi beban CPU
  delay(100);
}