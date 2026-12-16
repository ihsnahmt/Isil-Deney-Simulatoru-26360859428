# Isıl Deney Simülatörü

## Öğrenci Bilgileri
- **Ad Soyad:** AIHEMAITIAIHESANJIANG
- **Öğrenci No:** 26360859428
- **Ders:** Algoritma ve Programlama
- **Şube:** Şube 2

## Proje Hakkında
Bu proje, C programlama diliyle sekiz farklı malzeme üzerinde dokuz temel ısıl deneyi konsol ortamında simüle eder. Program; kullanıcıdan mühendis adı ve laboratuvar sicil numarasını alır, deney menüsünü sunar ve seçilen deneyi sekiz malzeme için hesaplar.

## Malzemeler
Alüminyum, Bakır, Demir, Gümüş, Altın, Kurşun, Titanyum ve Cam.

## Deneyler
1. Isı miktarı
2. Sıcaklık değişimi
3. Kütle ölçümü
4. Isı sığası
5. Boyca uzama
6. Hacimce genleşme
7. Isı iletimi
8. Isıtıcı süresi
9. Isıl denge (kalorimetre)

## Dosyalar
- `isi_deney_simulatoru.c`: C kaynak kodu
- `Isil_Deney_Raporu.pdf`: Proje raporu

## Derleme ve Çalıştırma
GCC bulunan bir sistemde terminalden:

```bash
gcc -std=c11 -Wall -Wextra -pedantic isi_deney_simulatoru.c -o isi_deney_simulatoru
./isi_deney_simulatoru
```

Windows'ta derlenen program `isi_deney_simulatoru.exe` adıyla çalıştırılabilir.

## Programın Yapısı
Her deney ayrı bir fonksiyon içinde yürütülür. Malzeme özellikleri paralel dizilerde tutulur. Sonuç dizileri dinamik bellekle ayrılır; bellek ayırma başarısızlığı kontrol edilir ve işlem sonunda bellek serbest bırakılır. Dizi elemanlarına pointer aritmetiğiyle erişilir. En büyük ve en küçük sonuçlar ortak karşılaştırma mantığıyla belirlenir.

## Kullanım
Program açıldığında mühendis adı ve laboratuvar sicil numarası girilir. Ardından menüden 1–9 arasında deney seçilir, istenen fiziksel değerler girilir ve sekiz malzemenin sonuçları görüntülenir. `0` seçeneği programı kapatır.

## Not
Bu depo, Algoritma ve Programlama dersi kapsamında hazırlanan Isıl Deney Simülatörü projesinin kaynak kodunu ve raporunu içerir.
