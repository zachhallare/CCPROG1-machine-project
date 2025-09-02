#include <stdio.h>
#include <windows.h>

// Main Program's Function Declarations.
int initialLogIn(const int nACCOUNT_NUMBER, int *pPinNumber);
void displayMainMenu(const int nACCOUNT_NUMBER, int *pPinNumber, float *pBalance, int *pMainProgramLoop, 
                     float aTransactionData[5][4], int *pTransactionCount, int *pTransactionNumber);

// Function Declarations Inside of Main Menu.
int changePin(int *pPinNumber);
void balanceInquiry(const int nACCOUNT_NUMBER, float *pBalance);
void deposit(float *pBalance, float aTransactionData[5][4], int *pTransactionCount, int *pTransactionNumber);
void withdraw(float *pBalance, float aTransactionData[5][4], int *pTransactionCount, int *pTransactionNumber);
void transferFunds(const int nACCOUNT_NUMBER, float *pBalance, float aTransactionData[5][4],
                   int *pTransactionCount, int *pTransactionNumber);
void payBills(float *pBalance, float aTransactionData[5][4], int *pTransactionCount, int *pTransactionNumber);
void addTransaction(float aTransactionData[5][4], int *pTransactionCount, int *pTransactionNumber, 
                    char cTransactionType, float fTransactionAmount, float fTotalBalance);
void viewTransactions(float aTransactionData[5][4], int *pTransactionCount);

// Added Functions Declarations (For Aesthetics).
void clearScreen(int nMillisecondsDelay);
void loadingAnimation(int cType);


/*  Handles user login by prompting for account & PIN number, allowing up to three attempts
    to log in, and terminates after three failed attempts.
    Precondition: nACCOUNT_NUMBER and pPinNumber points to the valid credentials.
    @param nACCOUNT_NUMBER - The valid expected account number.
    @param pPinNumber - A pointer to the expected six-digit PIN.
    @return 1 if login is successful, and 0 if fails after three attempts.
*/ 
int initialLogIn(const int nACCOUNT_NUMBER, int *pPinNumber)
{
    int nEnteredAccNum;     // Used to Confirm Account Number
    int nEnteredPinNum;     // Used to Confirm PIN Number
    int nNumOfAttempts;     // Used to Count the Number of Attempts.
    nNumOfAttempts = 0;    

    while (nNumOfAttempts < 3)      // Repeats until it reaches the maximum of 3 login attempts.
    {
        system("cls");

        // Asks user for Account Number and PIN Number.
        printf("Enter Account Number: ");
        scanf("%d", &nEnteredAccNum);
        printf("Enter PIN (Six Digits): ");
        scanf("%d", &nEnteredPinNum);

        // Checks if entered match the saved credentials.
        if (nEnteredAccNum == nACCOUNT_NUMBER && nEnteredPinNum == *pPinNumber)
        {
            printf("Welcome, %d!", nACCOUNT_NUMBER);
            clearScreen(1800);
            return 1;           // Indicates a successful login.
        }
        else 
        {
            nNumOfAttempts++;           // Increment failed attempts counter by 1.
            if (nNumOfAttempts < 3)     // Will execute on 1st and 2nd failed attempts.
            {
                printf("Sorry, the account number and PIN did not match. Please try again.");
                clearScreen(2250);
            }
            else {
                printf("Failed logins have reached three attempts. The transaction will be terminated!\n");
                Sleep(2250);
                loadingAnimation(2);    // Loads the log out animation.
                return 0;               // Closes the program after 3 attempts.
            }
        }
    }

    return 0;
}



/*  Display the main menu with options in banking operations for users to pick. Each option leads 
    to a different function for various purposes, while option 0 logs the user of the program.
    Precondition: pPinNumber, pBalance, pMainProgramLoop, pTransactionCount, and 
                pTransactionNumber must point to valid memory locations.
    @param nACCOUNT_NUMBER - User's account number for used identification. 
    @param pPinNumber - Pointer to the user's PIN for security operation.
    @param pBalance - Pointer to the user's account balance.
    @param pMainProgramLoop - Pointer controlling the main program loop status 
                            (Set 1 to continue, Set 0 to exit).
    @param aTransactionData - A 2D array storing various transaction details
                            (Keeps the last 5 transactions with 4 columns).
    @param pTransactionCount - Pointer to the current transaction index for recording.
    @param pTransactionNumber - Pointer to the number of transactions recorded.
    @return None. Manages the main user interactions and updates program state directly.
*/
void displayMainMenu(const int nACCOUNT_NUMBER, int *pPinNumber, float *pBalance, int *pMainProgramLoop, 
                     float aTransactionData[5][4], int *pTransactionCount, int *pTransactionNumber)
{
    int nEnteredChoice;      // Used to track the choice the user has made.
    nEnteredChoice = -1;     // Initialize to -1 to avoid accidentally picking a valid option.

    // Loops until the user to logs out or is forcibly logged out.
    while (nEnteredChoice != 0 && *pMainProgramLoop == 1)
    {
        // Displays available menu options.
        printf("[1] - Change PIN\n");
        printf("[2] - Balance Inquiry\n");
        printf("[3] - Deposit\n");
        printf("[4] - Withdraw\n");
        printf("[5] - Transfer Funds\n");
        printf("[6] - Pay Bills\n");
        printf("[7] - View Transactions\n");
        printf("[0] - Logout\n");

        // Asks user for their choice.
        printf("Enter option number: ");
        scanf("%d", &nEnteredChoice);

        // Handles the user menu choice.
        switch (nEnteredChoice)
        {
            case 1:    
                if (changePin(pPinNumber))      // Changes current PIN Number
                {
                    loadingAnimation(2);        // Loads the log out animation.
                    nEnteredChoice = 0;         // Return to login if PIN change is successful.
                }
                else
                {
                    loadingAnimation(2);        // Loads the log out animation.
                    *pMainProgramLoop = 0;      // Exit program if PIN change is unsuccessful.
                    nEnteredChoice = 0;         
                }
                break;
            case 2:     
                balanceInquiry(nACCOUNT_NUMBER, pBalance);      // Displays the total balance.
                loadingAnimation(1);    // Loads the returning to menu animation.
                break;
            case 3:     
                deposit(pBalance, aTransactionData, pTransactionCount, pTransactionNumber);     // Deposits money into account.
                loadingAnimation(1);    // Loads the returning to menu animation.
                break;
            case 4:
                withdraw(pBalance, aTransactionData, pTransactionCount, pTransactionNumber);    // Withdraws money from account.
                loadingAnimation(1);    // Loads the returning to menu animation.
                break;
            case 5:
                transferFunds(nACCOUNT_NUMBER, pBalance, aTransactionData, pTransactionCount, pTransactionNumber);    // Transfer funds to another accounts.
                loadingAnimation(1);    // Loads the returning to menu animation.
                break;
            case 6:
                payBills(pBalance, aTransactionData, pTransactionCount, pTransactionNumber);     // Pay bills using account balance.
                loadingAnimation(1);    // Loads the returning to menu animation.
                break;
            case 7:
                viewTransactions(aTransactionData, pTransactionCount);      // Show transaction history.
                loadingAnimation(1);    // Loads the returning to menu animation.
                break;
            case 0:
                loadingAnimation(2);    // Loads the log out animation.
                *pMainProgramLoop = 0;      // Ends the loop to 0 to logout.
                break;
            default:
                printf("Invalid option. Please choose a valid option.\n");     // Will repeat the loop if input is invalid.
                clearScreen(2000);          
                break;
        }
    }
}



/*  The changePin function allows the user to verify their current PIN, enter and confirm a new 
    valid PIN, ensuring it's different from the old one, with up to three attempts before failure.
    Precondition: pPinNumber must point to a valid integer PIN. 
    @param pPinNumber - Pointer to the current PIN to be updated.
    @return 1 - If the PIN change is successful and used less than 3 attempts.
    @return 0 - If the PIN change is unsuccessful after 3 or more attempts.
*/ 
int changePin(int *pPinNumber)
{
    int nEnteredOldPin;         // Used to confirm the old/current PIN.
    int nEnteredNewPin;         // Used to confirm the numbers of the new PIN.
    int nConfirmedPin;          // Used to confirm the new PIN again for safety.
    int nNumOfPinAttempts;      // Used to count the number of PIN attempts.
    nNumOfPinAttempts = 0;      // Initialize the attempt counter to 0.

    clearScreen(300);

    while (nNumOfPinAttempts < 3)      // Allow a maximum of 3 attempts to change PIN.
    {
        // Asks the user to enter their current PIN.
        printf("Enter current PIN (Six Digits [100000 - 999999]): ");
        scanf("%d", &nEnteredOldPin);

        // Checks if entered PIN matches the current PIN.
        if (nEnteredOldPin != *pPinNumber)      
        {
            printf("Invalid Pin. Entered PIN does not match with current PIN.\n");
            clearScreen(2250);
            nNumOfPinAttempts++;       // Increment attempt counter if PIN does not match.
        }
        else
        {
            // Asks the user to enter their new PIN.
            printf("Enter new PIN (Six Digits [100000 - 999999]): ");
            scanf("%d", &nEnteredNewPin);

            // Checks if the new PIN is a six-digit number.
            if (nEnteredNewPin < 100000 || nEnteredNewPin > 999999)
            {
                printf("Invalid PIN. New PIN must be a six-digit number.\n");
                clearScreen(2250);
                nNumOfPinAttempts++;       // Increment attempt counter if PIN does not match.
                continue;    // Asks the user to re-enter.
            }
            // Checks to ensure that the new PIN isn't the same as the old PIN.
            else if (nEnteredNewPin == *pPinNumber)    
            {
                printf("Invalid PIN. The PIN can't be the same as the previous one.\n");
                clearScreen(2250);
                nNumOfPinAttempts++;       // Increment attempt counter if PIN does not match.
                continue;    // Asks the user to re-enter.
            }

            // Prompt user to confirm the new PIN.
            printf("Confirm new PIN: ");
            scanf("%d", &nConfirmedPin);

            // Check if new PIN matches confirmation.
            if (nEnteredNewPin == nConfirmedPin)      
            {
                *pPinNumber = nEnteredNewPin;       // Update PIN if confirmation matches.
                printf("PIN changed successfully. Please re-login.\n");
                nNumOfPinAttempts = 0;      // Reset attempt counter for future use.
                clearScreen(2250);
                return 1;                   // 1 = PIN change is successful.
            }
            else 
            {
                printf("PIN do not match. Please try again.\n");  
                clearScreen(2250);
                nNumOfPinAttempts++;     // Increment attempt counter.
            }
        }

        // Exit program if Number of PIN attempts exceed their limit (3 attempts).
        if (nNumOfPinAttempts == 3) 
        {
            Sleep(200);
            printf("Failed to verify new PIN after three attempts.\n");
            Sleep(2250);
            return 0;               // 0 = PIN change is unsuccessful.
        }
    }

    return 0;
}



/*  Displays the user's Account Number and Total Balance.
    Precondition: pPinNumber must point to a valid integer PIN. 
    @param nACCOUNT_NUMBER - User's account number for used identification. 
    @param pPinNumber - Pointer to the user's PIN for security operation.
    @return None. Will simply display output.
*/ 
void balanceInquiry(const int nACCOUNT_NUMBER, float *pBalance)
{
    clearScreen(300);
    printf("Account Number: %d\n", nACCOUNT_NUMBER);            // Displays user's account number.
    printf("Your current balance is: P%.2f\n", *pBalance);      // Displays user's total balance.
    clearScreen(2750);
}



/*  Enables the user to select a denomination, input the number of bills to deposit, 
    confirms the deposit, updates balance, and records the transaction.
    Precondition: Valid pointers for balance, transaction data, transaction count and number.
    @param pBalance - Pointer to the user's current balance.
    @param aTransactionData - 2D array storing transaction records.
    @param pTransactionCount - Pointer to the total transaction count.
    @param pTransactionNumber - Pointer to the transaction ID for history.
    @return None. Updates the balance and logs the deposit if successful.
*/
void deposit(float *pBalance, float aTransactionData[5][4], int *pTransactionCount, int *pTransactionNumber)
{
    int nDenominationNumber;    // Used to identify the Denomination Number.
    int nDenominationValue;     // Used to identify the Denomination Value.
    int nNumberOfBills;         // Used to identify the Number of Bills.
    float fCurrentDeposit; 
    fCurrentDeposit = 0;        // Stores the current deposit amount.
    float fRunningDeposit;
    fRunningDeposit = 0;        // Stores the total deposit amount.
    char cMoreDeposits;         // Will be used if the user wants to keep depositing.
    int nContinueDepositing;   
    nContinueDepositing = 1;    // Sets the loop to true to continue depositing.
    int nDepositMade;
    nDepositMade = 0;           // If a deposit was made, it will add to the balance.

    do
    {
        clearScreen(300);

        // Ask user to choose the deposit denomination.
        printf("Choose your deposit denomination:\n");
        printf("[1] - P100\n");
        printf("[2] - P200\n");
        printf("[3] - P500\n");
        printf("[4] - P1000\n");
        printf("[0] - Cancel\n");
        printf("Denomination: ");
        scanf("%d", &nDenominationNumber);

        // Check if user wants to cancel the deposit.
        if (nDenominationNumber == 0)
        {
            printf("Deposit Canceled. Your balance is still P%.2f.\n", *pBalance);
            clearScreen(2250);
            nContinueDepositing = 0;    // Stops depositing process.
        }
        else
        {
            // Set the denomination value based on the user choice.
            switch (nDenominationNumber)
            {
                case 1: nDenominationValue = 100; break;
                case 2: nDenominationValue = 200; break;
                case 3: nDenominationValue = 500; break;
                case 4: nDenominationValue = 1000; break;
                default:
                    printf("Invalid denomination. Please try again.\n");
                    clearScreen(2250);
                    continue;      // Asks to select denomination value again.
            }

            // Ask user for the number of bills to deposit.
            printf("Number of bills (up to 10 bills only): ");
            scanf("%d", &nNumberOfBills);

            // Confirms the number of bills.
            if (nNumberOfBills <= 0 || nNumberOfBills >= 11)
            {
                printf("Invalid number of bills. Please enter a value between 1 and 10.\n");
                clearScreen(2250);
                continue;      // Ask for the number of bills again.
            }

            // Calculate and update current deposit.
            fCurrentDeposit = nDenominationValue * nNumberOfBills;
            fRunningDeposit += fCurrentDeposit;
            nDepositMade = 1;

            printf("Current Deposit: P%.2f\n", fCurrentDeposit);
            printf("Running Deposit: P%.2f\n", fRunningDeposit);

            // Ask if user wants to deposit more.
            printf("Do you wish to deposit more? (Y/N): ");
            scanf(" %c", &cMoreDeposits);

            // If the user doesn't want to deposit anymore.
            if (cMoreDeposits != 'y' && cMoreDeposits != 'Y')
            {
                nContinueDepositing = 0;    // Stops the depositing process.
            }
        }
    } while (nContinueDepositing == 1);     // Repeat until the deposit is completed or cancelled.


    // Only executes if a deposit was by the user.
    if (nDepositMade == 1)
    {
        // Updates overall balance with total deposit.
        *pBalance += fRunningDeposit;
        printf("Deposit Successful! Your new balance is P%.2f.\n", *pBalance);

        // Adds the deposit data for this transaction to the transaction history.
        addTransaction(aTransactionData, pTransactionCount, pTransactionNumber, 'D', +fRunningDeposit, *pBalance);
        
        clearScreen(2500);
    }
}



/*  Enables the user to input a withdrawal amount, validates it based on balance sufficiency, 
    the balance if valid, and records the transaction data for later on.
    Precondition: Valid pointers for balance, transaction data, transaction count and number.
    @param pBalance - Pointer to the user's current balance.
    @param aTransactionData - 2D array storing transaction records.
    @param pTransactionCount - Pointer to the total transaction count.
    @param pTransactionNumber - Pointer to the transaction ID for history.
    @return None. Updates the balance and logs the wtihdraw if successful.
*/
void withdraw(float *pBalance, float aTransactionData[5][4], int *pTransactionCount, int *pTransactionNumber)
{
    int nWithdrawalAmount;      // Used to identify the Withdrawal Amount.
    int nIsValidWithdrawal;     // Used to identify if the inputs were valid.
    nIsValidWithdrawal = 0;

    do
    {
        clearScreen(300);

        printf("How much do you wish to withdraw? Input '0' to cancel (Intervals of P100 only): ");
        scanf("%d", &nWithdrawalAmount);

        if (nWithdrawalAmount == 0)     // Will execute if the user wants to cancel the transaction.
        {
            printf("Transaction is canceled.\n");
            clearScreen(1800);
            nIsValidWithdrawal = 1;
        }
        else if (nWithdrawalAmount < 0)     // Will execute if user inputted a negative amount.
        {
            printf("You cannot withdraw a negative amount.\n");
            clearScreen(1800);
        }
        else if (nWithdrawalAmount > *pBalance)     // Will execute if money is insufficient.
        {
            printf("Sorry, your balance is insufficient. Your current balance is P%.2f.", *pBalance);
            clearScreen(2250);
        }
        else if (nWithdrawalAmount % 100 != 0)      // Will execute if money is not divisible by 100.
        {
            printf("You can only withdraw in intervals of P100.00.\n");
            clearScreen(2000);
        }
        else       // Will execute if transaction is valid.
        {
            nIsValidWithdrawal = 1;     // Ends the loop for withdraw function.
        }

    } while (nIsValidWithdrawal == 0);     // Repeat until the withdrawal amount is valid or cancelled.
    

    // Will only execute if withdrawal is valid.
    if (nWithdrawalAmount != 0)
    {
        // Updates overall balance with total deposit.
        *pBalance -= nWithdrawalAmount;
        printf("P%d.00 has been withdrawn.\n", nWithdrawalAmount);

        // Displays the updated balance of the user.
        printf("Your balance is P%.2f.\n", *pBalance);

        // Adds the withdrawal data for this transaction to the transaction history.
        addTransaction(aTransactionData, pTransactionCount, pTransactionNumber, 'W', -nWithdrawalAmount, *pBalance);

        clearScreen(2650);
    }
}



/*  Enables the transferring funds to another account by validating the target account number and 
    transfer amount, deducting the amount from the balance if valid, and logging the transaction.
    Precondition: Valid pointers for balance, transaction data, transaction count and number.
    @param nACCOUNT_NUMBER - User's account number for validation. 
    @param pBalance - Pointer to the user's current balance.
    @param aTransactionData - 2D array storing transaction records.
    @param pTransactionCount - Pointer to the total transaction count.
    @param pTransactionNumber - Pointer to the transaction ID for history.
    @return None. Updates the balance and logs the transfer funds if successful.
*/
void transferFunds(const int nACCOUNT_NUMBER, float *pBalance, float aTransactionData[5][4], 
                   int *pTransactionCount, int *pTransactionNumber)
{
    int nAccNumToTransferTo;        // Used to identify the account number to transfer to.
    float fTransferAmount;          // Used to identify the amount to transfer to that account.
    int nContinueTransfering;       
    nContinueTransfering = 1;       // Used to determine whether to continue looping.

    do
    {
        clearScreen(300);

        // Input the account number to transfer to.
        printf("Enter Account Number (Eight Digits [10000000 - 99999999]) or 0 to cancel: ");
        scanf("%d", &nAccNumToTransferTo);
    
        // Validate the given account number.
        if (nAccNumToTransferTo == 0)      // Will execute if the user wants to cancel the transaction.
        {
            printf("Transaction cancelled.\n");
            clearScreen(2000);
            nContinueTransfering = 0;      // Tranaction is cancelled if 0 is entered.
        }
        else if (nAccNumToTransferTo == nACCOUNT_NUMBER)   // Will execute if account to transfer to is the same as user's account number.
        {
            printf("You cannot transfer money to your own account number.\n");
            printf("Please enter a different account number.");
            clearScreen(2400);
        }
        else if (nAccNumToTransferTo < 10000000 || nAccNumToTransferTo > 99999999)    // Will execute if account number isn't within range.
        {
            printf("Account number must be eight digits and within the prescribed range.\n");
            printf("Please re-enter the account number.");
            clearScreen(2400);
        }
        else
        {
            // Input the transfer amount for that account.
            printf("Enter amount to transfer or 0 to cancel: ");
            scanf("%f", &fTransferAmount);
            
            // Validate the given transfer amount.
            if (fTransferAmount == 0)       // Will execute if user wants to cancel the transaction.
            {
                printf("Transaction cancelled. Going back to the main menu.");
                clearScreen(2000);
                nContinueTransfering = 0;      // Tranaction is cancelled if 0 is entered.
            }
            else if (fTransferAmount < 1 || fTransferAmount > 50000)        // Will execute if transfer amount is out of range.
            {
                printf("Transfer amount must be a positive value between 1 and 50000!\n");
                printf("Please re-enter.");
                clearScreen(2250);
            }
            else if (fTransferAmount > *pBalance)       // Will execute if the user has insufficient funds.
            {
                printf("Sorry, your balance is insufficient. Your current balance is P%.2f.", *pBalance);
                clearScreen(2000);
            }
            else
            {
                // Deduct the transfer amount from user's balance and confirm the transaction.
                *pBalance -= fTransferAmount;
                printf("%.2f has been transferred to %d.\n", fTransferAmount, nAccNumToTransferTo);

                // Displays the updated balance of the user.
                printf("Your new balance is P%.2f.\n", *pBalance);

                // Adds the transfer funds data for this transaction to the transaction history.
                addTransaction(aTransactionData, pTransactionCount, pTransactionNumber, 'T', -fTransferAmount, *pBalance);

                clearScreen(2650);
                nContinueTransfering = 0;   // Ends the loop for transfer funds function.
            }
        }

    } while (nContinueTransfering == 1);    // Repeat until the transaction is completed or cancelled.
}



/*  Enables the user to pay bills by selecting a biller, validating the payment amount, deducting
    it from the balance if valid, and logging the transaction or canceling if requested.
    Precondition: Valid pointers for balance, transaction data, transaction count and number.
    @param pBalance - Pointer to the user's current balance.
    @param aTransactionData - 2D array storing transaction records.
    @param pTransactionCount - Pointer to the total transaction count.
    @param pTransactionNumber - Pointer to the transaction ID for history.
    @return None. Updates the balance and logs the pay bills if successful.
*/
void payBills(float *pBalance, float aTransactionData[5][4], int *pTransactionCount, int *pTransactionNumber)
{
    int nUserBillerChoice;          // Determines the input of the user in biller number.
    int nSelectedBillerNumber;      // Validates the biller number chosen by the user.
    float fAmountToPay;             // Stores the amount to pay from the user to the biller.
    int nIsPaymentValid;            // Determines if the payment is valid or not.
    nIsPaymentValid = 1; 

    do 
    {
        clearScreen(300);

        // User inputs the biller number.
        printf("[1] - Biller 1\n");
        printf("[2] - Biller 2\n");
        printf("[3] - Biller 3\n");
        printf("[4] - Biller 4\n");
        printf("[5] - Biller 5\n");
        printf("[0] - Cancel\n");
        printf("Choose biller: ");
        scanf("%d", &nUserBillerChoice);

        if (nUserBillerChoice == 0)    // Will execute if user wants to cancel transaction.
        {
            printf("Pay Bills Cancelled.");
            clearScreen(2000);
            nIsPaymentValid = 0;      // Ends the loop and sends user back to main menu.
        }
        else
        {
            // Assign the selected biller number based on the user's choice.
            switch (nUserBillerChoice)
            {
                case 1: nSelectedBillerNumber = 1; break;
                case 2: nSelectedBillerNumber = 2; break;
                case 3: nSelectedBillerNumber = 3; break;
                case 4: nSelectedBillerNumber = 4; break;
                case 5: nSelectedBillerNumber = 5; break;
                default:
                    Sleep(300);
                    printf("The chosen biller is not available. Please choose again.");
                    clearScreen(2000);
                    continue;      // Ask user to try again if biller is invalid.
            }

            // User inputs the amount to pay to the biller.
            printf("Enter amount to pay: ");
            scanf("%f", &fAmountToPay);

            if (fAmountToPay <= 0)      // Will execute if the amount is not a positive number.
            {
                printf("Payment cannot be zero or less!");
                clearScreen(2000);
                continue;
            }
            else if (fAmountToPay > *pBalance)      // Will execute if balance is insuffient for the payment.
            {
                printf("Sorry, your balance is insufficient. Your current balance is P%.2f.", *pBalance);
                clearScreen(2250);
                continue;
            }
            else       // Will execute if payment is valid.
            {
                // Deduct the payment from the balance and confirm transaction.
                *pBalance -= fAmountToPay;
                printf("%.2f has been paid to Biller %d.\n", fAmountToPay, nSelectedBillerNumber);

                // Displays the updated balance of the user.
                printf("Your new balance is P%.2f.\n", *pBalance);

                // Adds the pay bills data for this transaction to the transaction history.
                addTransaction(aTransactionData, pTransactionCount, pTransactionNumber, 'P', -fAmountToPay, *pBalance);

                clearScreen(2650);
                nIsPaymentValid = 0;      // Exit the loop for the pay bills function.
            }
        }

    } while (nIsPaymentValid == 1);     // Repeat until the payment is valid or cancelled.
}



/*  Manages the transaction log by adding a new transaction, ensuring the log doesn't exceed its 
    maximum size by shifting older transactions, and updating the counters for later on.
    Precondition: The transaction data array must be initialized, and pointers must be valid.
    @param aTransactionData - 2D array storing transaction records.
    @param pTransactionCount - Pointer to the total transaction count.
    @param pTransactionNumber - Pointer to the transaction ID for history.
    @param cTransactionType - Transaction type ('D' for deposit, 'W' for withdrawal, etc).
    @param fTransactionAmount - Amount of the transaction (with '+' or '-').
    @param fTotalBalance - Updated total balance after each of the transaction.
    @return None. Modifies transaction log and counters directly.
*/
void addTransaction(float aTransactionData[5][4], int *pTransactionCount, int *pTransactionNumber, 
                    char cTransactionType, float fTransactionAmount, float fTotalBalance)
{
    int nMaxTransactions;       // Will store the max transactions to display.
    nMaxTransactions = 5;

    if (*pTransactionCount == nMaxTransactions)     // Will execute if transaction count reaches 5.
    {
        // Shift all transactions row up by 1 to give space for the next transaction. 
        for (int i = 0; i < nMaxTransactions - 1; i++)
        {
            for (int j = 0; j < nMaxTransactions - 1; j++)
            {
                aTransactionData[j][0] = aTransactionData[j + 1][j];
            }
            // aTransactionData[i][0] = aTransactionData[i + 1][0];    // Shifts the transaction number up 1.
            // aTransactionData[i][1] = aTransactionData[i + 1][1];    // Shifts the transaction type up 1.
            // aTransactionData[i][2] = aTransactionData[i + 1][2];    // Shifts the transaction amount up 1.
            // aTransactionData[i][3] = aTransactionData[i + 1][3];    // Shifts the total balance up 1.
        }
        (*pTransactionCount)--;     // Decremented to maintain correct indexing when shifting transactions.
    }

    // Log the new transaction at the next available spot at the top.
    aTransactionData[*pTransactionCount][0] = *pTransactionNumber;          // Column 1: Displays Transaction Number.
    aTransactionData[*pTransactionCount][1] = (float)cTransactionType;      // Column 2: Display Transaction Type.
    aTransactionData[*pTransactionCount][2] = fTransactionAmount;           // Column 3: Display Transaction Amount.
    aTransactionData[*pTransactionCount][3] = fTotalBalance;                // Column 4: DisplayTotal Balance.

    (*pTransactionCount)++;     // Increment transaction count (array) per transaction.
    (*pTransactionNumber)++;    // Increment tranaction number (display table) per transaction.
}



/*  Displays a formatted array of transaction details, including transaction number, type, 
    amount, and running balance, with simple animations for readability.
    Precondition: aTransactionData contains valid transaction records, and *pTransactionCount 
                specifies the number of transactions. 
    @param aTransactionData - 2D array storing transaction records.
    @param pTransactionCount - Pointer to the total transaction count.
    @return None. Will simply print the transaction history.
*/
void viewTransactions(float aTransactionData[5][4], int *pTransactionCount)
{
    clearScreen(300);

    printf("Transaction #     Transaction Type     Type Amount     Running Balance\n");
    printf("----------------------------------------------------------------------\n");

    if (*pTransactionCount == 0)        // Will execute if there's no transaction made yet.
    {
        printf("                   No transactions have been made\n\n");
        Sleep(1600);
    }
    else        // Will execute if a transaction is made.
    {
        for (int nIndex = 0; nIndex < *pTransactionCount; nIndex++)
        {
            Sleep(50);

            // Displays the Transaction Number.
            printf("%-16.0f  ", aTransactionData[nIndex][0]); 
            

            // Displays the Full Transaction Type.
            char *cTransactionType;
            switch ((char)aTransactionData[nIndex][1])
            {   
                case 'D': cTransactionType = "Deposit"; break;
                case 'W': cTransactionType = "Withdraw"; break;
                case 'T': cTransactionType = "Transfer of Funds"; break;
                case 'P': cTransactionType = "Bills Payment"; break;
            }
            printf("%-21s", cTransactionType);
        
            
            // Displays the Transaction Amount.
            printf("P %+9.2f", aTransactionData[nIndex][2]);

            // Displays the Running Balance.
            printf("       P %+10.2f\n", aTransactionData[nIndex][3]);

            Sleep(550);    // Delays each transaction for readability. 
        }

    clearScreen(4600);
    }
}



/*  Clears the console screen after a timed delay set by me.
    Precondition: nMillisecondsDelay specifies the delay in milliseconds.
    @param nMillisecondsDelay - Time to wait before clearing the screen.
    @return None.
*/
void clearScreen(int nMillisecondsDelay)
{
    Sleep(nMillisecondsDelay);      // Freezes the screen depending on how long I want it.
    system("cls");                  // Clears the screen for Windows systems only.
}



/*  Displays a loading animation based on the type of operation.
    Precondition: Valid cType is passed (1 or 2).
    @param cType - Determines the operation (1 = main menu, 2 = log out).
    @return None.
*/
void loadingAnimation(int cType)
{
    switch (cType)
    {
        case 1: printf("Returning to main menu"); break;      // Plays when the user goes back to main menu.
        case 2: printf("\nLogging out"); break;               // Plays when the user logs out of the ATM.
    }

    Sleep(250);    

    for (int nIndex = 0; nIndex < 3; nIndex++)
    {
        printf(".");        // Will print three dots for the animation effect.
        Sleep(350);
    }

    printf("\n");
    clearScreen(500);

    if (cType == 2)         // Will only execute if logging out.
    {
        printf("Log out successful.\n");
        Sleep(1000);
    }
}


