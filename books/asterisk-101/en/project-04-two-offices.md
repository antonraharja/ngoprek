# Part 5 mini-project: Two offices, one phone line

The company has a main office and a branch. Only the main office has a
contract with a provider. The branch makes its outside calls through the
main office, and helps to answer the office number.

## What to build

Three servers: the main office, the branch, and the practice provider.
Clone the virtual machine once more:

| Server | Address |
|---|---|
| Main office | 192.168.1.12 |
| Practice provider | 192.168.1.22, as in Chapter 18 |
| Branch | 192.168.1.32 |

If your computer is too small for three machines, build the configuration
and check it with `dialplan show`.

Requirements:

- The branch phone (201, extension 5601) and the main office call each
  other with four digits.
- The branch can make local, long-distance and mobile calls through the
  main office. International calls are refused.
- Emergency calls from the branch work.
- The main office decides which calls are allowed. The branch only passes
  them on.
- 5500 rings the front desk for 15 seconds, then the desk at the branch
  for 20 seconds, then plays a message.
- If the connection to the main office is down, people at the branch hear
  a message instead of silence.

## Files

In `projects/04-two-offices/`:

- `projects/04-two-offices/main/`: the files that change on the main
  server, compared with Chapter 19.
- `projects/04-two-offices/branch/`: the files of the branch. It also needs
  `exercises/11/pjsip.conf` and `exercises/09/extensions.conf`.

There is no starter this time. Begin with your files from Chapters 17 to
19. In the project files the branch has the address 192.168.1.22. Change it
to 192.168.1.32 if you run all three servers.

## Hints

- Draw the path of a call from the branch to a mobile number. It passes
  three servers. Which context does it enter on each?
- `[from-branch]` is a class of service, like `[store]`. Give it exactly
  the contexts the branch needs.
- At the branch, one pattern for everything with a 9 is enough. The main
  office checks the number.
- Do not include `to-branch` in `[from-branch]`.
- The caller ID of outside calls is set in `[dial-out]` at the main
  office. The branch does not have to do anything.
- For the last requirement, look at `DIALSTATUS` at the branch.

## Test list

| From | Dial | Expected |
|---|---|---|
| 201 | 5503 | the store rings |
| 101 | 5601 | the branch rings |
| 201 | 92000000 | the provider reads back 2000000 |
| 201 | 900, then ten digits | "cannot be completed" |
| 103 | 5500, 101 does not answer | after 15 seconds the branch rings |
| 201 | 5501, Asterisk stopped at the main office | a message. In the first minute it comes after about 30 seconds of waiting. |

## What you cannot use yet

Ring groups and queues, which let several people answer one number in a
better way. They come in the next part.

## Done?

When all calls behave as in the list, look at the number of calls that
MAX_OUTSIDE_CALLS allows. It now has to be enough for two offices. Go on
to Part 6: [Chapter 21](21-call-records.html).
