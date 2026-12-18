# Kullanım Kılavuzu (MANUAL)

## 1. Orkestrasyon Betikleri (`scripts/`)
| Betik | Görev |
|---|---|
| `./scripts/start.sh` | Ağ, volume, PostgreSQL ve uygulama konteynerini başlatır (idempotent). |
| `./scripts/status.sh` | Konteyner, PostgreSQL sağlığı, ağ, volume ve imaj durumunu gösterir. |
| `./scripts/stop.sh` | Konteynerleri ve ağı kaldırır; veritabanı verileri (`sis-pgdata`) korunur. |
| `./scripts/reset.sh` | Konteynerleri, ağı ve volume'u silerek tüm verileri sıfırlar. |
| `./scripts/push.sh <kullanici>` | Uygulama imajını `v1.0` ve `latest` etiketleriyle Docker Hub'a yükler. |

## 2. CLI Komutları (`./sis`)
~~~bash
./sis help
./sis add Oktay Uysal oktay@okul.mail Bilgisayar 3.50
./sis list
./sis get 1
./sis update 1 Oktay Uysal oktay.uysal@okul.mail Bilgisayar 3.85
./sis delete 1
./sis test
~~~

## 3. Doğrulama, Transaction ve Hata Yönetimi
- Ad, soyad ve bölüm alanları boş olamaz; e-posta geçerli formatta ve benzersiz (`UNIQUE`) olmalıdır.
- GPA değeri `0.00` ile `4.00` aralığında olmalıdır.
- Çok adımlı veritabanı işlemleri transaction içinde yürütülür; hata durumunda `ROLLBACK` yapılır.
- Yetki hatası alınırsa `sudo usermod -aG docker "$USER" && newgrp docker` çalıştırın; temiz kurulum için `./scripts/reset.sh && ./scripts/start.sh` kullanın.
