#include <ESP8266WiFi.h>
#include <espnow.h>
#include <DHT.h>

#define DHTPIN D4     // Pin yang terhubung ke DHT22
#define DHTTYPE DHT22 // Tipe DHT (DHT22)

// Inisialisasi DHT
DHT dht(DHTPIN, DHTTYPE);

// MAC address tujuan
uint8_t mac_addr_tujuan[] = {0xC8, 0xF0, 0x9E, 0x75, 0x29, 0x60};

// Struktur data yang diterima
typedef struct struct_message {
  float temperature;
  float humidity;
} struct_message;
struct_message data_kirim;

// Callback jika data terkirim
void cb_kirim(uint8_t *mac_addr, uint8_t _status) {
  Serial.print("Status Pengiriman: ");
  if (_status == 0){
    Serial.println("Sukses");
  }
  else{
    Serial.println("Gagal");
  }
}

void setup() {
  Serial.begin(115200);
  
  // Inisialisasi DHT
  dht.begin();

  // Mengatur ESP ke mode station
  WiFi.mode(WIFI_STA);

  // Inisialisasi ESP-NOW
  if (esp_now_init() != 0) {
    Serial.println("Gagal Inisialisasi ESP-NOW");
    return;
  }
  
  // Mendaftarkan fungsi callback
  esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
  esp_now_register_send_cb(cb_kirim);
  
  // Menambahkan peer
  esp_now_add_peer(mac_addr_tujuan, ESP_NOW_ROLE_SLAVE, 1, NULL, 0);
}

void loop() {
  // Membaca data suhu dan kelembaban
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  // Memeriksa apakah pembacaan data berhasil
  if (isnan(h) || isnan(t)) {
    Serial.println("Gagal membaca data dari DHT sensor!");
    return;
  }

  // Mengisi data yang akan dikirim
  data_kirim.temperature = t;
  data_kirim.humidity = h;

  // Mengirim data
  esp_now_send(mac_addr_tujuan, (uint8_t *) &data_kirim, sizeof(data_kirim));

  // Menampilkan data yang dikirim ke Serial Monitor
  Serial.print("Suhu: ");
  Serial.print(t);
  Serial.print(" *C, Kelembaban: ");
  Serial.print(h);
  Serial.println(" %");

  // Jeda sebelum membaca dan mengirim data lagi
  delay(2000);
}