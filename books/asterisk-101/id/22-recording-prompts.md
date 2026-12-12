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

## Siapa yang boleh merekam?

Semua orang yang bisa menekan 75XX bisa mengganti salam perusahaan. Karena
itu nomor-nomor ini punya context sendiri, `[prompts]`, dan hanya kantor yang
meng-include-nya. Tambahkan satu baris ke `[office]` di
`/etc/asterisk/extensions.d/phones.conf`:

    [office]
    include = out-emergency
    include = internal
    include = services
    include = prompts
    ...

    $ sudo install -o asterisk -g asterisk -m 640 exercises/22/extensions.d/prompts.conf /etc/asterisk/extensions.d/
    $ sudo asterisk -rx "dialplan reload"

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

    $ sudo apt install sox
    $ sox greeting.wav -r 8000 -c 1 -b 16 prompt-01.wav
    $ sudo install -o asterisk -g asterisk -m 644 prompt-01.wav /var/lib/asterisk/sounds/custom/

Panggilan telepon dengan G.722 membawa 16000 sampel per detik. Untuk kualitas
yang lebih baik, tambahkan versi kedua dengan akhiran `.wav16` dan
`-r 16000`:

    $ sox greeting.wav -r 16000 -c 1 -b 16 -t wav prompt-01.wav16
    $ sudo install -o asterisk -g asterisk -m 644 prompt-01.wav16 /var/lib/asterisk/sounds/custom/

Asterisk memilih file yang cocok dengan panggilannya. Kalau nanti kamu
mengganti salah satunya, ganti juga yang satunya lagi.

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
