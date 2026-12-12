# 26. Queue — Solusi PR

Coba setiap soal sendiri dulu. Selalu siapkan `queue show`. Perintah ini
memberi tahu apakah masalahnya ada di penelepon (tidak ada di queue) atau di
anggota (tidak tersedia).

## Soal 1 — Strategi yang mana?

**Soal.** Pilih strategi untuk tiga tim.

**Cara berpikir.** Apakah urutan daftarnya penting? Haruskah pekerjaannya
dibagi rata? Atau kecepatan yang paling penting?

**Solusi yang dikerjakan.**

1. `linear`, dengan kedua mahasiswa di urutan pertama. **Penalty** melakukan
   hal yang sama dengan lebih tepat: `member=PJSIP/101,1` hanya dipanggil
   kalau semua orang dengan penalty 0 sibuk.
2. `rrmemory` atau `fewestcalls`.
3. `ringall`.

**Kesalahan umum.** Memakai `fewestcalls` untuk tim yang salah satu
anggotanya mulai belakangan. Orang baru itu punya nol panggilan, dan mendapat
setiap panggilan sampai jumlahnya menyusul yang lain.

## Soal 2 — Queue untuk penjualan

**Soal.** Queue dengan orang-orang yang login, dan sebuah pesan kalau tidak
ada siapa-siapa.

**Cara berpikir.** Template-nya sudah mencakup sebagian besar. "Menolak
penelepon kalau tidak ada yang login" adalah `joinempty=no`. Kalau orang
terakhir keluar saat seseorang menunggu, `leavewhenempty=yes` mengakhiri
penantian itu.

**Solusi yang dikerjakan.**

```ini
; ---- add to queues.conf ----
[sales](queue-template)
strategy=ringall
joinempty=no
leavewhenempty=yes

; ---- copy to extensions.d/hw26-2.conf ----
[services]
exten = 3262,1,Answer()
    same = n,Queue(sales,,,,120)
    same = n,NoOp(Queue ended with ${QUEUESTATUS})
    same = n,Playback(vm-nobodyavail)
    same = n,Hangup()

exten = *82,1,Answer()
    same = n,AddQueueMember(sales,PJSIP/${CHANNEL(endpoint)})
    same = n,Playback(agent-loginok)
    same = n,Hangup()

exten = *83,1,Answer()
    same = n,RemoveQueueMember(sales,PJSIP/${CHANNEL(endpoint)})
    same = n,Playback(agent-loggedoff)
    same = n,Hangup()
```

**Kesalahan umum.** Membiarkan `joinempty=yes` dari template. Penelepon
menunggu dua menit padahal tidak ada siapa-siapa.

## Tantangan — Pelanggan penting lebih dulu

**Soal.** Taruh pelanggan dari sebuah daftar di depan.

**Cara berpikir.** Sebelum `Queue`, cari penelepon di database. Kalau ada
entrinya, atur prioritas yang lebih tinggi. Angka yang lebih besar didahulukan.

**Solusi yang dikerjakan.**

    exten = 2100,1,Answer()
        same = n,ExecIf($["${DB(vip/${CALLERID(num)})}" != ""]?Set(QUEUE_PRIO=10))
        same = n,Queue(support,,,,300)

Tambahkan pelanggan di console:
`database put vip 084000000001 yes`.

**Kesalahan umum.** Mengatur variabelnya setelah `Queue`. Pada saat itu
penantiannya sudah selesai.

## Selesai?

Sekarang penelepon menunggu dalam urutan yang benar. Supaya mereka masuk ke
queue yang tepat, biarkan mereka memilih: [Bab 27](27-voice-menu.html).
