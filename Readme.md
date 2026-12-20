# Calculator

## Description

This is a **[Calculator](https://github.com/SREEKEDHARNATH/Calculator) app** with **interactive buttons** and lots of **features** and it is made for **[Terra](https://terra.hackclub.com)**.

## Features

* **Buttons** and you can use **keyboard** too.
* Shows **date** and **time**.
* **Shutdown** button.
* **Familiar arrangement**.
* **Good sound**.
* **Volume controls**.
* **Histroy**.
* Ability to **Save history** and **Volume settings** in **conf.txt**.

## Key combos

* **Ctrl + c** to **copy**.
* **Ctrl + v** to **paste** but this **doesnt do anyting just for fun** as it will be discarded when you press any key.
* **Ctrl + x** to **cut**.
* **c** to **clear** or **Ctrl + backspace**.
* **Backspace** to **remove character**.
* **Hold h** to **view history** upto 14 entries.
* **del** for **deletion** in history.
* **up arrow** to **increase volume** by **1**.
* **shift + up arrow** to **increase volume** by **5**.
* **ctrl + up arrow** to **increase volme** by **10**.
* **down arrow** to **decrease volume** by **1**.
* **shift + down arrow** to **decrease volume** by **5**.
* **ctrl + down arrow** to **decrease volme** by **10**.
* **m** to **mute** it or **unmute** it.
* **Ctrl + s** to **save history** as **history.log**.
* Press **+(shift + equals)** to **add**.
* Press **-** to **substract**.
* Press **/** to **divide**.
* Press **enter** it works as **=**.
* Press **p** or **escape** or **ctrl + w** or **ctrl + q** to **quit**.

## Steps to run

* Either **download exec.sip manually** or use this **terminal** command

```bash
mkdir exec && cd exec && wget "https://github.com/SREEKEDHARNATH/Calculator/releases/download/v1.0/exec.zip"
```

* **Unzip** it and **go into** it.

```bash
unzip exec.zip && rm exec.zip
```

* **Chmod** and **run** it.

```bash
chmod +x ./p && ./p
```

* **Clean** up.

```bash
cd .. && rm -rf exec
```

## How to make it from source

**Make sure** you have **[git](https://git-scm.com/install/linux)** and **[cmake](https://cmake.org/download/) installed**.

* **Clone** repo.

```bash
git clone https://github.com/SREEKEDHARNATH/Calculator.git
```

* **Go into** it and **set up**.

```bash
cd Calculator && mkdir build && cmake -B build
```

* **Compile**.

```bash
cmake --build build
```

* **Run** it.

```bash
cd build && ./p
```

* **Clean** up.

```bash
cd .. && cd .. && rm -rf Calculator
```

## Tech Stack

* Language:- **[C++](https://en.wikipedia.org/wiki/C%2B%2B)** 20.
* Framework:- **[Sdl2](https://wiki.libsdl.org/SDL2/FrontPage)**.
* Build tool:- **[Cmake](https://cmake.org)**.

## To do

Maybe **multiple modes** but i am **lazy** so i will **not do it**.

### Ai declaration

**None**.

## Credits

[Sound Effect by](https://pixabay.com/users/dragon-studio-38165424/?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=393908) DRAGON-STUDIO from [Pixabay](https://pixabay.com//?utm_source=link-attribution&utm_medium=referral&utm_campaign=music&utm_content=393908)

**Except** the **sound** effect **all** assets **are hand drawn**.
