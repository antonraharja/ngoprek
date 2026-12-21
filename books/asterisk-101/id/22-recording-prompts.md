# 22. Merekam prompt sendiri

Menu suara, pengumuman dan salam membutuhkan rekaman. Mikrofon yang paling
mudah adalah telepon di mejamu. Bab ini memberimu nomor-nomor untuk merekam
dan memutar seratus prompt.

## Prompt berdasarkan nomor

| Tekan | Yang terjadi |
|---|---|
| 7501 | merekam prompt 01, sampai kamu menekan `#` |
| 7601 | memutar prompt 01 |
| 7502, 7602 | sama untuk prompt 02, dan seterusnya sampai 99 |

`exercises/22/extensions.d/prompts.conf`:

```ini
[prompts]
; 75XX: record prompt XX. Press # to stop.
exten = _75XX,1,Answer()
    same = n,Wait(1)
    same = n,Playback(vm-rec-temp)
    same = n,Record(recordings/prompt-${EXTEN:2}.wav,0,120,k)
    same = n,NoOp(Recording ended with ${RECORD_STATUS})
    same = n,Hangup()

; 76XX: play prompt XX back.
exten = _76XX,1,Answer()
    same = n,Wait(1)
    same = n,Playback(recordings/prompt-${EXTEN:2})
    same = n,GotoIf($["${PLAYBACKSTATUS}" = "SUCCESS"]?done)
    same = n,Playback(invalid)
    same = n(done),Hangup()
```

`Record(name.wav,silence,maximum,options)`:

- `recordings/prompt-01.wav` disimpan di
  `/var/lib/asterisk/sounds/custom/`. Paketnya membuat `recordings/` sebagai
  link ke direktori ini, satu-satunya direktori suara yang boleh ditulisi
  Asterisk.
- `0`: jangan berhenti saat hening. Kamu boleh berhenti sejenak.
- `120`: paling lama dua menit.
- `k`: simpan rekaman kalau penelepon menutup telepon.

Setelah `Playback`, variabel `PLAYBACKSTATUS` berisi `SUCCESS` atau
`FAILED`. Kalau prompt-nya tidak ada, penelepon mendengar "invalid".

## Bagaimana rekamannya berakhir?

Baris `NoOp` menulis alasannya ke console:

    [7501@office:5] NoOp("PJSIP/101-00000005", "Recording ended with DTMF")

| `RECORD_STATUS` | Mengapa berakhir |
|---|---|
| `DTMF` | Penelepon menekan `#`. |
| `TIMEOUT` | Batas maksimum tercapai, di sini dua menit. |
| `SILENCE` | Tidak ada yang berbicara selama waktu di nilai kedua. Dengan `0` ini tidak pernah terjadi. |
| `HANGUP` | Penelepon menutup telepon. Di sini kamu tidak melihatnya, karena setelah telepon ditutup dialplan tidak lanjut ke baris `NoOp`. |

Dengan `3` sebagai ganti `0`, rekaman berhenti setelah tiga detik hening, dan
Asterisk memotong bagian hening itu. Itu cocok untuk pesan pendek, tapi tidak
untuk prompt: kamu boleh berhenti untuk bernapas.

Sekarang coba sesuatu yang terjadi di setiap kantor. Rekam prompt 01, lalu
tekan 7501 lagi, berubah pikiran setelah bunyi beep, dan langsung tutup
telepon. Tekan 7601. Di pengujian kami terdengar "invalid". Lihat file-nya:

```bash
ls -l /var/lib/asterisk/sounds/custom/
```

Output:

    -rw-r--r-- 1 asterisk asterisk     44 Dec 12 21:02 prompt-01.wav
    -rw-r--r-- 1 asterisk asterisk 168596 Dec 12 21:02 prompt-02.wav

44 byte adalah header file WAV tanpa suara sama sekali. `Record` mengosongkan
file lama saat mulai, bukan saat selesai, dan `k` menyimpan apa pun yang ada.
Salam yang lama sudah hilang. Kalau kamu menutup telepon dua detik kemudian,
hasilnya file berisi dua detik suara ruangan, dan itulah yang didengar
penelepon.

## Dengarkan dulu, baru ganti

Solusinya adalah merekam ke tempat lain dulu.
`exercises/22/practice/22-safe-record.conf` menambahkan nomor `422101` sampai
`422199`:

```ini
[prompts]
; 4221XX: record a draft of prompt XX. The old prompt stays until you press 1.
exten = _4221XX,1,Answer()
    same = n,Wait(1)
    same = n(again),Record(recordings/draft-${EXTEN:4}.wav,0,120)
    same = n,NoOp(Draft ended with ${RECORD_STATUS})
    same = n(listen),Playback(recordings/draft-${EXTEN:4})
    same = n,Read(KEY,vm-review,1,,1,10)
    same = n,GotoIf($["${KEY}" = "1"]?keep)
    same = n,GotoIf($["${KEY}" = "2"]?listen)
    same = n,GotoIf($["${KEY}" = "3"]?again)
    same = n,Playback(vm-goodbye)
    same = n,Hangup()
    same = n(keep),Set(DIR=${ASTDATADIR}/sounds/recordings)
    same = n,System(mv "${DIR}/draft-${EXTEN:4}.wav" "${DIR}/prompt-${EXTEN:4}.wav")
    same = n,GotoIf($["${SYSTEMSTATUS}" = "SUCCESS"]?saved)
    same = n,Playback(something-terribly-wrong)
    same = n,Hangup()
    same = n(saved),Log(NOTICE,Prompt ${EXTEN:4} replaced by ${CALLERID(num)})
    same = n,Playback(vm-msgsaved)
    same = n,Hangup()
```

1. Rekaman masuk ke `draft-01.wav`. Prompt yang sedang dipakai tidak berubah.
2. Kamu mendengar draft itu, lalu `vm-review`: tekan 1 untuk menerima, 2 untuk
   mendengarkan lagi, 3 untuk merekam ulang. Rekaman yang sama dipakai
   voicemail.
3. Baru setelah tombol 1, `mv` menaruh draft di tempat prompt. Kalau kamu
   menutup telepon sebelum itu, tidak ada yang berubah.
4. `Log` mencatat siapa yang mengganti prompt yang mana:

       NOTICE[...] Ext. 422101: Prompt 01 replaced by 5501

`System` menjalankan perintah shell Linux. Itu berbahaya dengan teks yang bisa
dipilih penelepon. Di sini satu-satunya bagian yang berubah adalah
`${EXTEN:4}`, dan pattern `_4221XX` tidak meloloskan apa pun selain dua angka.
`SYSTEMSTATUS` berisi `SUCCESS` kalau perintahnya berhasil.

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/22/practice/22-safe-record.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

File ini menambah isi context `[prompts]`. Setelah kantor meng-include-nya
(bagian berikutnya), nomor-nomor ini ikut berfungsi.

## Siapa yang boleh merekam?

Semua orang yang bisa menekan 75XX bisa mengganti salam perusahaan. Karena
itu nomor-nomor ini punya context sendiri, `[prompts]`, dan hanya kantor yang
meng-include-nya. Tambahkan satu baris ke `[office]` di
`/etc/asterisk/extensions.d/phones.conf`:

Output:

    [office]
    include = out-emergency
    include = internal
    include = services
    include = prompts
    ...

```bash
sudo install -o asterisk -g asterisk -m 640 exercises/22/extensions.d/prompts.conf /etc/asterisk/extensions.d/
sudo asterisk -rx "dialplan reload"
```

Tekan 7501 dan ucapkan: "Selamat datang. Untuk dukungan, tekan 1. Untuk ruang
konferensi, tekan 2. Untuk meja depan, tekan 0." Tekan `#`. Lalu tekan 7601. Kamu
akan memakai prompt ini di Bab 27.

## Rekaman yang baik

- Tulis teksnya dulu dan baca keras-keras dua kali.
- Sebutkan tujuan sebelum tombolnya: "untuk dukungan, tekan 1". Pendengar
  menunggu kata "dukungan" dan baru setelah itu membutuhkan nomornya.
- Pendek. Empat pilihan cukup untuk satu menu.
- Pakai ruangan yang tenang dan telepon berkabel, bukan perangkat
  handsfree.
- Simpan teks beserta nomor prompt-nya di sebuah file. Setahun lagi tidak ada
  yang ingat prompt 14 untuk apa.

## File dari tempat lain

Kamu juga bisa memakai rekaman yang dibuat di komputer, atau oleh pengisi
suara profesional. Asterisk membutuhkan WAV dengan satu channel, 16 bit, dan
8000 sampel per detik. `sox` mengonversinya:

```bash
sudo apt install sox
sox greeting.wav -r 8000 -c 1 -b 16 prompt-01.wav
sudo install -o asterisk -g asterisk -m 644 prompt-01.wav /var/lib/asterisk/sounds/custom/
```

Panggilan telepon dengan G.722 membawa 16000 sampel per detik. Untuk kualitas
yang lebih baik, tambahkan versi kedua dengan akhiran `.wav16` dan
`-r 16000`:

```bash
sox greeting.wav -r 16000 -c 1 -b 16 -t wav prompt-01.wav16
sudo install -o asterisk -g asterisk -m 644 prompt-01.wav16 /var/lib/asterisk/sounds/custom/
```

Asterisk memilih file yang cocok dengan panggilannya. Kalau nanti kamu
mengganti salah satunya, ganti juga yang satunya lagi.

### Potong ujungnya, atur volumenya

Rekaman lewat telepon diawali sejenak hening dan diakhiri bunyi klik tombol.
Ada yang keras, ada yang pelan. `sox` memperbaiki keduanya:

```bash
cd /var/lib/asterisk/sounds/custom
sox prompt-02.wav /tmp/new.wav silence 1 0.1 1% reverse silence 1 0.1 1% reverse gain -n -3
soxi -D prompt-02.wav /tmp/new.wav
```

Output:

    10.534500
    4.999500

```bash
sudo install -o asterisk -g asterisk -m 644 /tmp/new.wav prompt-02.wav
```

`silence 1 0.1 1%` membuang semua yang ada sebelum suara pertama yang lebih
keras dari satu persen. `sox` hanya bisa melakukannya di awal, jadi `reverse`
membalik rekamannya, ujung akhirnya dipotong, dan `reverse` kedua membaliknya
kembali. `gain -n -3` membuat bagian paling keras di setiap prompt sama
kerasnya. File uji kami adalah nada dengan hening di sekitarnya. Ruangan yang bising membutuhkan
lebih dari 1%, misalnya 3%. Dengarkan `/tmp/new.wav` sebelum memasangnya: nilai
yang terlalu tinggi memotong bunyi awal yang pelan.

## Bahasa lain

Pesan suara yang ikut dengan paket berbahasa Inggris. Asterisk mencari suara
di direktori dengan nama bahasanya, misalnya `sounds/id/`, dan memakai yang
berbahasa Inggris kalau sebuah file tidak ada. Bahasa ditentukan per telepon,
di `pjsip.conf`:

    language=id

Kamu bisa mengisi direktori itu sedikit demi sedikit dengan rekamanmu
sendiri, memakai nama file yang sama: `vm-intro`, `vm-nobodyavail`, dan
seterusnya. Taruh di `/usr/share/asterisk/sounds/id/`.

::: try-this
Rekam kalimat yang sama dua kali: sekali dengan telepon di dekat mulut, dan
sekali dari jarak setengah meter. Bandingkan. Lalu tentukan di mana
mikrofonnya sebaiknya berada.
:::

## Kalau tidak berhasil

| Yang kamu lihat | Yang perlu diperiksa |
|---|---|
| `File recordings/prompt-01 does not exist in any format` | Namanya, dan direktori `/var/lib/asterisk/sounds/custom/`. |
| `Unable to open ... Permission denied` saat merekam | Direktorinya harus milik `asterisk`. |
| 76XX mengatakan "invalid", padahal file-nya ada | Ukurannya. 44 byte adalah rekaman kosong. |
| File hasil konversi diputar terlalu cepat atau terlalu lambat | File itu tidak punya 8000 sampel per detik. Periksa dengan `soxi file.wav`. |

## PR

Bab ini tidak punya halaman solusi.

::: homework
### Soal 1 — Empat prompt

Tulis teks untuk prompt-prompt ini dan rekam sebagai 02 sampai 05: kantor
tutup; mohon tunggu sebentar; semua rekan kami sedang sibuk; terima kasih
sudah menelepon.

### Soal 2 — Pakai salah satunya

Ganti `ss-noservice` di nomor 5500 (Bab 13) dengan prompt "kantor tutup"
buatanmu.

### Tantangan — Jangan sampai tertimpa

Ubah 75XX supaya menolak merekam kalau prompt-nya sudah ada, dan
memberitahukannya. Fungsi `STAT(e,filename)` memberi tahu apakah sebuah file
ada. Fungsi ini membutuhkan path lengkap. Tambahkan nomor kedua yang tidak
menghapus apa pun, tapi mengganti nama prompt lama.
:::

Lanjutkan ke [Bab 23](23-music-on-hold.html).
