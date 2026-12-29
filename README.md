# Pulau

**Dynamic island mungil untuk Windows.** Satu file `.exe` sekitar 57 KB, ditulis dengan C dan Win32 murni, tanpa Electron, .NET, ataupun installer. Di island tampil sepasang mata bercahaya yang hidup, berkedip, mengikuti kursor, dan bereaksi pada kondisi laptop. Kalau kursor ditahan di atasnya, island membuka cincin jadwal sholat.

> Status: **versi awal (v0.1)**. Sudah dicoba kompilasi, tetapi belum diuji luas di banyak perangkat Windows. Laporkan bug lewat Issues.

## Unduh

1. Buka halaman **[Releases](../../releases)** lalu unduh `Pulau-windows.zip`.
2. Ekstrak, taruh folder di tempat tetap (misalnya `Documents\Pulau`), lalu jalankan `Pulau.exe`.

Windows SmartScreen mungkin memperingatkan karena file belum bertanda tangan digital. Pilih **More info → Run anyway**, atau build sendiri dari kode di repo ini.

## Fitur

- Mata bercahaya yang berkedip dan mengikuti kursor, ditambah gerak halus dan napas pelan
- Reaksi mata: marah (baterai di bawah 20%), geli (klik 4 kali), tenang saat mengecas, haus, menguap (21.00), dan tidur (22.00–05.00)
- Jam di island bisa dipilih: mata saja, jam, atau jam + tanggal
- 12 gaya: Klasik, Aurora, Kaca, Matcha, Night Tokyo, Senja, Neon, Sakura, Laut, Galaksi, Hutan, Retro
- Ukuran island 1–100% (bawaan 80%)
- Aksesori mata: tanpa, pita, mahkota, antena
- Jadwal sholat 5 waktu (kriteria Kemenag), dalam bentuk cincin 24 jam
- Pengingat minum tiap 20 menit, pengingat tidur, dan timer
- Mode jangan ganggu otomatis saat game atau aplikasi layar penuh
- Opsi menyembunyikan island dari rekaman layar
- Opsi jalan otomatis saat Windows mulai
- Panel pengaturan berupa halaman geser (Tampilan, Perilaku, Pengingat)

## Cara pakai

| Aksi | Hasil |
|---|---|
| Tahan kursor di island | Membuka cincin jadwal sholat |
| Klik 4 kali cepat | Mata geli |
| Klik kanan island | Membuka pengaturan |
| Roda mouse di pengaturan | Pindah halaman |

Pengaturan disimpan di `pulau.ini` di samping `Pulau.exe`.

## Suara pengingat

Buat folder `sounds` di samping `Pulau.exe`, lalu isi dengan file `.mp3` berikut. Kalau file tidak ada, Pulau memakai bunyi bawaan Windows.

`minum.mp3` · `tidur.mp3` · `sholat.mp3` · `alarm.mp3`

## Lokasi jadwal sholat

Jadwal dihitung di komputer (tanpa internet) untuk **Batam** (1,13° LU, 104,05° BT). Koordinat ini masih tertanam di `src/pulau.c` (variabel `lat` dan `lon`); ubah lalu build ulang untuk kota lain. Waktu mengikuti zona waktu Windows. Cocokkan dengan jadwal resmi setempat sebelum dipakai sebagai acuan ibadah.

## Build dari kode

Butuh [mingw-w64](https://www.mingw-w64.org/):

```sh
./build.sh
```

atau langsung:

```sh
x86_64-w64-mingw32-gcc -Os -s -municode -mwindows src/pulau.c -o bin/Pulau.exe -lgdi32 -lwinmm -lshell32 -ladvapi32 -lm
```

## Batasan dan rencana

- RAM belum diukur secara resmi. Ukurlah lewat Task Manager (tab Details).
- Belum ada: kalender dan tugas, kontrol musik dan lirik, notifikasi di island, dock, tangkap layar, ekspor/impor pengaturan, dan deteksi kamera.
- Lokasi sholat belum bisa diubah dari pengaturan.

## Lisensi

Belum dipilih. Tambahkan file `LICENSE` sebelum dipublikasikan (misalnya MIT).
