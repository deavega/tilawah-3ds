# Tilawah 3DS

<img src="docs/ikon.png" width="96" alt="Ikon Tilawah 3DS">

Pembaca Al-Qur'an luring untuk **Nintendo 3DS, 3DS XL, 2DS, dan seri New**. Mushaf di layar atas, terjemahan Kemenag di layar sentuh.

<p align="center"><img src="docs/mock.png" width="460" alt="Tilawah di Nintendo 3DS"></p>

![Tampilan](docs/tampilan.png)

> Ada masalah? Laporkan lewat [issue](https://github.com/deavega/tilawah-3ds/issues) dengan menyebut model konsol.

Versi lain: [PSP dan PS Vita](https://github.com/deavega/tilawah) · [Nintendo DS](https://github.com/deavega/tilawah-ds) · [Nintendo Switch](https://github.com/deavega/tilawah-switch)

## Fitur

- Teks Mushaf Standar Indonesia dengan huruf LPMQ Isep Misbah, mengalir seperti mushaf
- Terjemahan Kemenag Edisi Penyempurnaan 2019, catatan kaki, dan transliterasi
- Tajwid berwarna; tiap ayat bisa dibuka hukum bacaannya beserta alasannya
- 35 materi tajwid dan tanda waqaf dengan contoh ayat; 151 contoh bisa didengar langsung di kata yang dimaksud, tanpa perlu paket murotal (X)
- Cari `yasin`, `2:255`, `baqarah 255`, `juz 30`, atau kata terjemahan
- Posisi baca tersimpan otomatis, penanda, 4 tema, 3 ukuran huruf
- Murotal Syekh Mahmud Khalil Al-Husary per ayat, dengan pengulangan untuk hafalan

## Unduh

| Berkas | Isi | Ukuran |
|---|---|---|
| [Tilawah.cia](https://github.com/deavega/tilawah-3ds/releases/latest/download/Tilawah.cia) | dipasang lewat FBI, muncul di menu utama | 9 MB |
| [Tilawah-3DS.zip](https://github.com/deavega/tilawah-3ds/releases/latest/download/Tilawah-3DS.zip) | `.cia` dan `.3dsx` (Homebrew Launcher) | 8 MB |
| [murotal-juz30.zip](https://github.com/deavega/tilawah/releases/download/v1.2/murotal-juz30.zip) | suara Al-Fatihah + Juz 30 (opsional) | 42 MB |
| [murotal-30juz.zip](https://github.com/deavega/tilawah/releases/download/v1.2/murotal-30juz.zip) | suara lengkap 114 surah (opsional) | 1,2 GB |

## Pasang

Perlu custom firmware (Luma3DS). Pilih salah satu:

- **CIA:** salin `Tilawah.cia` ke kartu SD, pasang lewat FBI.
- **3DSX:** ekstrak `Tilawah-3DS.zip`, salin folder `3ds` ke akar kartu SD, buka lewat Homebrew Launcher.

Untuk suara, ekstrak salah satu zip murotal, lalu salin folder `murotal` ke `/3ds/Tilawah/`.

```text
Kartu SD
└── 3ds/
    └── Tilawah/
        ├── Tilawah.3dsx              (hanya untuk cara 3DSX)
        ├── save.dat                  (dibuat otomatis: posisi baca, penanda)
        └── murotal/                  (opsional)
            ├── 001.mur
            ├── ...
            └── 114.mur
```

Pastikan tidak bertumpuk menjadi `murotal/murotal/001.mur`.

**Muncul "Butuh DSP firmware"?** Tekan L + Bawah + SELECT untuk membuka menu Rosalina, pilih *Miscellaneous options*, lalu *Dump DSP firmware*. Cukup sekali per konsol.

## Tombol saat membaca

| Tombol | Fungsi |
|---|---|
| R / L | halaman mushaf berikut / sebelumnya |
| Atas / Bawah | gulir terjemahan, lalu pindah ayat |
| Kiri / Kanan | surah sebelumnya / berikutnya |
| A | menu |
| B | kembali / hentikan murotal |
| X | tajwid ayat ini |
| Y | simpan / hapus penanda |
| SELECT | putar / jeda murotal |
| START | pengaturan |

Semua tombol di layar bawah bisa disentuh; geser untuk menggulir.

## Berkas `.mur`

Satu berkas `.mur` berisi MP3 per ayat dari EveryAyah.com untuk satu surah, ditambah daftar posisi tiap ayat. Suaranya tidak dikompresi ulang. `unduh_murotal.py` disediakan bagi yang ingin membuatnya sendiri.

## Bangun sendiri

Perlu devkitARM, libctru, dan 3dstools; untuk `.cia` juga makerom dan bannertool.

```bash
make
```

- `src/app.c`: aplikasi; `src/main.c`: kartu, layar, dan suara; `src/gambar.c`: perender
- `src/host.c` dan `sim.sh`: simulator desktop untuk pengujian
- `tools/build.py`: membuat `romfs/quran.dat` dari `quran.json` milik dataset di bawah (`QURAN_JSON=/lokasi/quran.json python3 build.py`); `tools/tajwid.py`: mesin tajwid; `tools/source.py`: daftar koreksi spasi

## Kredit dan sumber data

| Bagian | Sumber |
|---|---|
| Teks Arab, terjemahan, transliterasi, catatan kaki | Kementerian Agama RI, *Al-Qur'an dan Terjemahannya*, Edisi Penyempurnaan 2019 ([quran.kemenag.go.id](https://quran.kemenag.go.id)) |
| Dataset JSON | [haidarhafiz21/alquran-terjemahan](https://github.com/haidarhafiz21/alquran-terjemahan) |
| Murotal | Syekh Mahmud Khalil Al-Husary, rekaman per ayat dari [EveryAyah.com](https://everyayah.com) |
| Huruf Arab | LPMQ Isep Misbah, © Lajnah Pentashihan Mushaf Al-Qur'an, Kementerian Agama RI |
| Huruf Latin | [Inter](https://github.com/rsms/inter) oleh Rasmus Andersson (SIL OFL 1.1) |
| Data pembanding tajwid | [cpfair/quran-tajweed](https://github.com/cpfair/quran-tajweed) (CC BY 4.0) |
| Waktu tiap kata untuk suara contoh tajwid | [cpfair/quran-align](https://github.com/cpfair/quran-align) (CC BY 4.0); potongan suara dari murotal Al-Husary, everyayah.com |
| Pemutar MP3 | [minimp3](https://github.com/lieff/minimp3) oleh lieff (CC0) |
| SDK | [libctru](https://github.com/devkitPro/libctru) dan alat devkitPro; [makerom](https://github.com/3DSGuy/Project_CTR); [bannertool](https://github.com/carstene1ns/3ds-bannertool) |

Hak atas teks, terjemahan, huruf, dan rekaman tetap pada pemiliknya masing-masing. Bila Anda pemilik hak dan berkeberatan, silakan buka [issue](https://github.com/deavega/tilawah-3ds/issues).

## Catatan

- Aplikasi ini **bukan produk resmi** Kementerian Agama dan **belum ditashih** LPMQ.
- Sebagian spasi yang salah ketik di sumber dirapikan tanpa mengubah huruf atau harakat; daftarnya ada di `tools/source.py`.
- Tajwid dihitung otomatis dan materinya ditulis sebagai ringkasan. Untuk belajar tajwid, talaqqi dengan guru tetap yang utama.
