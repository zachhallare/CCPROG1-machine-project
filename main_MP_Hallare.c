/****************************************************************** 
This is to certify that this project is my own work, based on 
my  personal  efforts  in  studying  and  applying  the  concepts 
learned. I have constructed the functions and their respective 
algorithms 
and corresponding code by myself. The program was run, tested, 
and debugged by my own efforts. I further certify that I have 
not copied in part or whole or otherwise plagiarized the work 
of other students and/or persons.  

Zach Benedict I. Hallare, DLSU ID# 12410314 
******************************************************************/

/* 
    Description: The program is an ATM machine simulator.
    Programmed by: Zach Benedict I. Hallare | S13B
    Last modified: Nov. 24, 2024
    Version: gcc 13.2.0
    [Acknowledgements: 
    1. https://youtu.be/87SH2Cn0s9A?si=dH1vuI1HEtDjyMzD
    2. https://www.w3schools.com/c/c_arrays.php
    3. https://www.tutorialspoint.com/how-to-clear-console-in-c
    4. https://aruneworld.com/programming-language/c/c-library/c-library-windows-h/
    5. https://www.freecodecamp.org/news/how-to-print-a-string-in-c/
    ] 
*/ 

#include <stdio.h>
#include <windows.h>
#include "functions_MP_Hallare.c"

int main() 
{
    // VARIABLE DECLARATIONS.
    // User Information Variables.
    const int nACCOUNT_NUMBER = 12410314;       // Permanent Account Number of the User.
    int nPinNumber;                             
    nPinNumber = 123456;                        // Default Pin Number of the User.
    int *pPinNumber = &nPinNumber;    
    float fBalance;                             
    fBalance = 1000;                            // Total Account Balance of the User.
    float *pBalance = &fBalance;

    // Start and Exit Variables.
    int nMainProgramLoop;                       // Acts as the On and Off Switch for the Program.
    nMainProgramLoop = 1;                       // If set to 1, the program runs. If not, it closes.
    int *pMainProgramLoop = &nMainProgramLoop;
    int nLogInSuccess;                          // Acts as the On and Off Switch for the Login.
    nLogInSuccess = 0;                          // Once it's set to 1, it goes to the main menu.

    // Transaction Data Variables (for Transaction History).
    float aTransactionData[5][4] = {0};         // An array that has 5 rows and 4 columns for transactions.
    int nTransactionCount;                      // Keeps track of the total number of transactions.
    nTransactionCount = 0;
    int *pTransactionCount = &nTransactionCount;
    int nTransactionNumber;                     // Transaction numbering begins from 1 (column 1 of Array).
    nTransactionNumber = 1;                     // It's used to avoid confusion with arrays later on.
    int *pTransactionNumber = &nTransactionNumber;


    // The Main Program Loop will keep running while it's set to 1.
    while (*pMainProgramLoop == 1) 
    {
        // User will try attempting to login first.
        nLogInSuccess = initialLogIn(nACCOUNT_NUMBER, pPinNumber);

        if (nLogInSuccess) 
        {
            // Displays main menu if login is successful.
            displayMainMenu(nACCOUNT_NUMBER, pPinNumber, pBalance, pMainProgramLoop, 
                            aTransactionData, pTransactionCount, pTransactionNumber);
        }
        else 
        {
            // Sets it to 0 to end the program if login is unsuccessful.
            *pMainProgramLoop = 0;
        }
    }

    return 0;
}

