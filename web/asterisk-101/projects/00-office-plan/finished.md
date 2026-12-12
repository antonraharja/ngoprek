# Office plan: a small shop with an office

## 1. People and phones

| Who or where | Kind of phone | Account | Extension |
|---|---|---|---|
| Front desk | desk phone | 101 | 5501 |
| Office | softphone on a laptop | 102 | 5502 |
| Store | wireless phone | 103 | 5503 |
| Warehouse | desk phone | 104 | 5504 |

## 2. Numbers that are not a phone

| Number | What it does |
|---|---|
| 5500 | the office number, rings the front desk |
| 70 | the voice menu |
| 71 | voicemail |
| 86 | echo test |
| 2100 | the support queue |
| 6000 | the meeting room |

## 3. Who may call what

| Group | Other phones | Services | Local | Mobile | International |
|---|---|---|---|---|---|
| Office | yes | yes | yes | yes | yes, with a PIN |
| Store | yes | yes | yes | no | no |
| Warehouse | yes | no | no | no | no |

Emergency numbers: every phone, always.

## 4. An outside call arrives

1. Monday to Friday, 08:00 to 17:00: the voice menu answers.
2. The caller presses 1 for support or 0 for the front desk.
3. If nobody answers in 20 seconds, the caller can leave a voicemail.
4. Outside office hours, the caller hears a message and can leave a voicemail.

## 5. Network

| Device | Address |
|---|---|
| Router | 192.168.1.1 |
| Phone server | 192.168.1.12 |
| Phones | 192.168.1.100 to 192.168.1.150, from the router (DHCP) |

## 6. Calls at the same time

Busiest moment of the day: Monday, 09:00 to 10:00
Calls between phones at that moment: 1
Outside calls at that moment: 2
