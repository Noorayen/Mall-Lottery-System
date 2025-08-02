# Mall Lottery System

This is a simple command-line application to run a lottery. Participants can be added, and a winner is selected through an elimination process.

## How It Works

The system is built in C and uses a circular linked list to manage the list of participants. Each participant has a unique ID, a name, and a contact number. Duplicate contact numbers are not allowed.

The lottery process is a variation of the Josephus problem. Here's a step-by-step breakdown:
1.  A random number `k` (between 1 and 5, inclusive) is chosen as the "step count".
2.  Starting from the first participant, the program counts `k` participants along the circular list.
3.  The `k`-th participant is eliminated.
4.  This process repeats with the remaining participants until only one person is left.
5.  The last remaining person is declared the winner.
6.  A log of the elimination process and the final winner is saved to `lottery_results.txt`.

## How to Run

To use this program, you need a C compiler (like GCC) installed on your system.

1.  **Compile the code:**
    Open a terminal or command prompt and navigate to the directory containing `Lottery.c`. Run the following command to compile the program:
    ```bash
    gcc Lottery.c -o Lottery.exe
    ```

2.  **Run the program:**
    After successful compilation, run the program with this command:
    ```bash
    .\Lottery.exe
    ```

## How to Use

Once the program is running, you will see a menu with the following options:

1.  **Add Participant**
    - Select this option to add a new participant to the lottery.
    - You will be prompted to enter the participant's name and contact number.
    - The name can contain spaces, but the contact number cannot.

2.  **View Participants**
    - This option displays a list of all currently registered participants, including their ID, name, and contact number.

3.  **Start Lottery (random k)**
    - This option starts the lottery elimination process.
    - You need at least two participants to start the lottery.
    - The program will display the randomly chosen step count `k` and show each participant as they are eliminated.
    - The winner will be announced at the end.
    - After the lottery is finished, the participant list is cleared for the next round.

4.  **Exit**
    - This will exit the program.
