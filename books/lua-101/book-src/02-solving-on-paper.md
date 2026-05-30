# 02. Solving problems on paper first

Most people, when they start programming, jump straight to the
keyboard. They open a file, stare at it for a minute, type something,
delete it, type something else, get stuck, get frustrated, and
decide programming is hard. They are not wrong that it is hard — but
the hard part is not the typing. The hard part is the *thinking*.

The good news: the thinking can be done on paper, away from the
computer, with no risk of making anything go wrong. A pencil costs
nothing to erase. A program that does the wrong thing costs hours to
fix. This chapter shows you the simple picture-language called a
**flowchart** that lets you sketch a program before you write it.

## Why bother with paper?

Three reasons:

1. **Changing your mind is free.** Cross a box out. Draw a new one.
   On the computer, that same change might be ten minutes of
   re-typing.
2. **You see the whole shape at once.** A program on a screen
   scrolls. Twenty lines look fine, but you cannot see lines 1 and
   20 at the same time. A flowchart fits on a page.
3. **You think more slowly.** That sounds bad, but it is good. Most
   bugs come from skipping past the part you have not thought
   through. Pencils are slower than typing, which forces you to
   notice when you do not actually know what comes next.

Professional programmers do not always use flowcharts. But every
professional programmer, somewhere, has a way of slowing down and
thinking before typing. For your first programs, paper is the right
tool.

## The four flowchart shapes

This book uses a tiny set of shapes. There are more in textbooks;
you do not need them.

| Shape             | Meaning                                |
|-------------------|----------------------------------------|
| Rounded oval      | The start or end of the program.       |
| Rectangle         | An action — something happens.         |
| Diamond           | A question with a yes/no answer.       |
| Arrow             | What comes next. Follow the arrow.     |

On screen, those four shapes look like this — a rounded **start/end**,
a rectangular **action**, a diamond **question**, and the **arrows**
that join them:

```flowchart
N a oval 0 0 Start or end
N b action 1 0 An action
N c decision 2 0 A question?
E a b
E b c
```

On a real piece of paper you would draw the same ovals, rectangles, and
diamonds by hand. Either is fine.

## A worked example: making a sandwich

A flowchart for "make a peanut butter and jam sandwich":

```flowchart
N s oval 0 0 Start
N a action 1 0 Take two slices of bread
N b action 2 0 Lay them flat on a plate
N c action 3 0 Spread peanut butter|on slice 1
N d action 4 0 Spread jam on slice 2
N e action 5 0 Put slice 2 on top|of slice 1
N f oval 6 0 Done
E s a
E a b
E b c
E c d
E d e
E e f
```

Read it from top to bottom. Each arrow means *now do this*. There
are no questions in this flowchart — every step happens, in order,
every time. The whole flowchart is one straight line down the page.

## Reading a flowchart out loud

A good test of a flowchart is to read it aloud, tracing your finger
along the arrows. For the sandwich flowchart:

> *Start. Take two slices of bread. Then lay them flat on a plate.
> Then spread peanut butter on slice 1. Then spread jam on slice 2.
> Then put slice 2 on top of slice 1. Done.*

If reading it out loud sounds natural, the flowchart is probably
right. If it sounds like something is missing, something probably
is.

## A flowchart with a question

A flowchart with a yes/no question uses a diamond. Two arrows leave
the diamond — one labelled `yes`, one labelled `no`. They lead to
different actions, and afterwards the two paths usually join back up.

A flowchart for "should I bring an umbrella?":

```flowchart
N s oval 0 1 Start
N q decision 1 1 Is it raining?
N up action 2 0 Pick up umbrella
N lv action 2 2 Leave umbrella
N w oval 3 1 Walk to school
E s q
E q up label=yes
E q lv label=no
E up w
E lv w
```

Now there are two possible paths through the program. One day the
program runs the left side, another day it runs the right side. The
question decides which.

::: try-this
On paper, draw a flowchart for *should I wear a coat?* with one
diamond. The question is "is it cold outside?". The two outcomes
are "put on coat" and "leave coat behind". They join back up at
"walk out the door".
:::

## A flowchart with a loop

The third pattern is **doing the same thing again and again** until
something changes. In a flowchart, that is an arrow that points
*back* to a step you have already passed.

A flowchart for "wash the dirty dishes":

```flowchart
N s oval 0 1 Start
N q decision 1 1 Are there dirty dishes?
N d oval 1 2 Done
N w action 2 1 Wash one dish
E s q
E q d label=no
E q w label=yes
E w q route=back
```

Read it out loud:

> *Start. Are there dirty dishes? If no, done. If yes, wash one
> dish. Then go back up and ask the question again.*

Every loop has two parts: a **question** (when do we stop?) and an
**action** (what do we do each time?). If you cannot say both out
loud, the loop is not finished yet.

## When NOT to use a flowchart

Flowcharts are a tool for thinking, not a rule. For a program that
fits in three lines you do not need a flowchart. For a program with
ten or twenty steps, a flowchart often pays for the time it takes
to draw.

A good rule for now: if you cannot picture the whole program in
your head at once, draw a flowchart first.

## Homework

Paper homework. No computer needed. Tear pages out of an old
notebook if you have to.

::: homework
### Problem 1 — Brush your teeth

Draw a flowchart for the morning brush-your-teeth routine. Use only
actions (rectangles). No questions, no loops. Five to seven steps is
about right. Start from *pick up the toothbrush* and end at *put the
toothbrush back*.

### Problem 2 — What to watch

Draw a flowchart for *choose something to watch*. Include exactly
one diamond with the question *have I seen this episode before?*.
If the answer is yes, the flowchart should loop back and pick again.
If no, the flowchart should end with *press play*.

### Problem 3 — What to wear

Draw a flowchart for *decide what to wear today*. Include at least
two diamonds. Suggested questions: *is it cold?* and *is it
raining?*. Each question leads to a different action (or pair of
actions). At the end, the flowchart joins back up and ends with
*put it on and leave*.

### Challenge — A loop with a counter

Draw a flowchart for *push ten press-ups*. The flowchart must use a
loop — that is, an arrow that points back to an earlier step. It
must stop after exactly ten, not nine and not eleven. Hint: you will
need a number that goes up by one each time and a question that
checks whether the number has hit ten yet.
:::

Stuck or finished? Open the
[homework solutions page](02-solving-on-paper-solutions.html).
