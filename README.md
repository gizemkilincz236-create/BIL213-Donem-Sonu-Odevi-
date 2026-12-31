# Kampüs İçi Ulaşım ve Durak Geçmişi Sistemi

BİL213 Veri Yapıları Laboratuvarı Dersi – Dönem Sonu Ödevi (2026–2027 Güz Dönemi)

## Grup Üyeleri
- **Ad Soyad** *(Öğrenci No)*
- *(Diğer grup üyelerini buraya ekleyiniz)*

## Senaryo Açıklaması
Bu uygulama, bir üniversite kampüsündeki binalar ve duraklar arasındaki ulaşım ağını modelleyen menülü bir C konsol programıdır. Program başlangıçta 7 örnek kampüs durağı (*Ana Kapı, Rektörlük, Mühendislik Fak., Merkezi Kütüphane, Yemekhane, Spor Salonu, Yurtlar*) ve bu durakları birbirine bağlayan çift yönlü yollarla açılır.

Kullanıcı:
- Kampüs duraklarını ve komşuluk matrisini görüntüleyebilir,
- Yeni durak veya yol ekleyebilir (mevcut yol mesafesini güncelleyebilir),
- Bir duraktan ulaşılabilecek tüm durakları ve iki durak arasındaki en az duraklı rotayı **BFS (Genişlik Öncelikli Arama)** ile bulabilir,
- Bağlı duraklar arasında hareket edip gezdiği durak geçmişini takip edebilir ve **"Önceki durağa dön"** özelliğiyle geldiği yoldan geri dönebilir.

## Kullanılan Veri Yapıları

| Uygulamadaki özellik | Veri yapısı | Neden bu yapı? |
|---|---|---|
| Durakları listeleme, yol haritasını gösterme, yeni durak/yol ekleme (Menü 1–4) | **Graf** (Komşuluk Matrisi) | Duraklar düğüm, yollar kenardır; iki durak arasında doğrudan yol olup olmadığı ve mesafesi `O(1)` sürede kontrol edilir. |
| BFS ile ulaşılabilir durakları bulma (Menü 5) | **Graf + Kuyruk** (Bağlı Liste – `struct` & `malloc`) | BFS algoritması düğümleri keşif sırasına (FIFO) göre işler; kuyruk ile seviyeli arama doğal ve verimli şekilde yapılır. |
| İki durak arası en az duraklı rota bulma (Menü 6) | **Graf + Kuyruk** (Bağlı Liste – `struct` & `malloc`) | Kuyruk tabanlı BFS, ağırlıksız adım sayısına göre hedefe ulaşan ilk rotanın en az duraklı rota olmasını garanti eder. |
| Durağa gitme ve önceki durağa dönme (Menü 7–8) | **Graf + Yığın** (Bağlı Liste – `struct` & `malloc`) | En son ziyaret edilen durak her zaman ilk geri dönülen duraktır (LIFO). Yığın bu geri alma davranışına birebir uyar. |
| Gezilen durak geçmişini listeleme (Menü 9) | **Yığın** (Bağlı Liste – `struct` & `malloc`) | Yığının üstünden (`top`) altına doğru yazdırma, en sondan başa doğru durak geçmişini doğrudan verir. |

## Derleme ve Çalıştırma
```bash
gcc kampus_ulasim.c -o kampus_ulasim -Wall -Wextra
./kampus_ulasim
```
*(Windows ortamında çalıştırmak için: `kampus_ulasim.exe`)*

## Boş Yapı ve Hata Kontrolleri
- **Boş yığın:** Henüz başka durağa gidilmeden `8 - Önceki Durağa Dön` seçilirse program çökmez, `"Gecmis bos! Geri donulecek onceki durak yok."` uyarısını verir.
- **Boş kuyruk:** `kuyruktanCikar()` fonksiyonu kuyruk boşken çağrılırsa `"Kuyruk bos!"` uyarısı vererek güvenli şekilde `-1` döndürür.
- **Ulaşılamayan durak:** Yol bağlantısı olmayan bir durak için `5` veya `6` seçildiğinde uygun bilgi mesajı gösterilir.
- **Geçersiz girişler:** Harf/hatalı menü seçimi, geçersiz durak numarası, negatif mesafe veya kapasite aşımı durumları güvenli şekilde yönetilir.

## Ekran Görüntüleri
> **Ödev kuralı:** Menüdeki her seçeneği (0–9 arası, ayrıca boş yığın uyarısını) en az bir kez çalıştırıp ekran görüntülerini bu klasöre (ör. `ekran_goruntuleri/`) ekleyiniz ve aşağıdaki listeyi doldurunuz.

- [ ] **Menü 1 – Durakları Listele**
- [ ] **Menü 2 – Yol Haritasını Goster (Matris)**
- [ ] **Menü 3 – Yeni Yol Ekle / Guncelle**
- [ ] **Menü 4 – Yeni Durak Ekle**
- [ ] **Menü 5 – BFS ile Ulasilabilir Duraklar**
- [ ] **Menü 6 – En Az Durakli Rota Bul (BFS)**
- [ ] **Menü 7 – Duraga Git (Konum Degistir)**
- [ ] **Menü 8 – Onceki Duraga Don** *(hem boş geçmiş hem dolu geçmiş)*
- [ ] **Menü 9 – Gezilen Durak Gecmisini Goster**
- [ ] **Menü 0 – Cikis**
