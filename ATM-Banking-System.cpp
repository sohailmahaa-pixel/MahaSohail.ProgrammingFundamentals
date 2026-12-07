#include <iostream>
#include <string>
using namespace std;
int main()
{
	// Welcome Screen
	cout << "\t\t\t \t      Welcome to the HBL ATM  " << endl;
	cout << "\nDear user, \nplease insert your Debit/Credit Card and press Enter to continue..." << endl;
	cin.get();

	// Variables Declaration & Initialization 
	int choice;
	int pin, attempts = 0;
	double balance = 30000;
	double amount = 30000;
	double deposit_amount, withdraw_amount;
	string last_transaction = "No Transactions yet";

	// PIN fixed = 3108
	cout << "Enter your 4 digits PIN: ";
	cin >> pin;

	//Using while loop to allow maximum 3 attempts before the ATM locks.
	while (attempts < 3)
	{
		//Pin Verifcation using if-else statement
		if (pin == 3108)
		{
			cout << endl;
			cout << "User Identifed: MAHA SOHAIL\nAccess Granted!" << endl;

			//Using do-while loop to display the Main Menu Interface after every choice entered

			do {
				//Main Menu Interface of the ATM 
				cout << " \n\t\t\t\t\t\t  ---MAIN MENU---" << endl;
				cout << "\t\t\t\t\t\t1. Check Balance \n \t\t\t\t\t\t2. Deposit Money \n\t\t\t\t\t\t3. Withdraw Money\n\t\t\t\t\t\t4. Mini Statement \n \t\t\t\t\t\t5. Exit " << endl;
				cout << "\nEnter your desired operation number: ";
				cin >> choice;

				//Using switch statement to operate the system.
				switch (choice)
				{
					//To check balance
				case 1:
					cout << "\nDear user, \nyour current balance is: PKR " << balance << endl;
					break;

					//To deposit money
				case 2:

					cout << "\nEnter amount to deposit: PKR ";
					cin >> deposit_amount;
					amount = balance;
					balance = balance + deposit_amount;

					//Over-flow check using if-else.
					if (deposit_amount > 5000)
						cout << "Transaction Error! (BALANCE OVERFLOW)";
					else
						cout << "\n\t\t\tTRANSACTION SUCCESSFUL! \nDear user, \nyour updated balance is: PKR " << balance << endl;

					last_transaction = "Deposit of " + to_string(deposit_amount);

					break;

					// To withdraw money
				case 3:
					cout << "\nEnter amount to withdraw: PKR ";
					cin >> withdraw_amount;


					//Balance sufficieny check using if-else
					if (withdraw_amount > 30000)
						cout << "INSUFFICIENT BALANCE" << endl;
					else {
						balance = balance - withdraw_amount;
						cout << "\n\t\t\tWITHDRAWAL SUCCESSFUL! \nDear user, your remaining balance is: PKR " << balance << endl;

						last_transaction = "Withdrawal of " + to_string(withdraw_amount);

					}
					break;

					//To display mini statement    
				case 4:
					if (last_transaction == "No transactions yet")
						cout << "\n\t\t\t\t\t\t  NO TRANSACTIONS PERFORMED YET" << endl;
					else

					{
						cout << " \n\t\t\t\t\t\t  ---MINI STATEMENT---" << endl;
						cout << "Balance before transaction: PKR " << amount << endl;

						cout << "Balance after transaction(s): PKR " << balance << endl;

						cout << "LAST TRANSACTION: " << last_transaction;

						// Transaction date and time
						cout << "\n\t\t\t30/09/25 ; 2:00 PM";
						cout << endl;
						cout << endl;
					}
					break;

					//Exit Screen
				case 5:
					cout << "\n\t\t\t \t  Thank you for using HBL ATM! Goodbye :) " << endl;
					break;

					//In case of input except 1 to 5
				default:
					cout << "\n\t\t\t \t Invalid Choice! Please try again" << endl;

				}

			} while (choice != 5);



			return 0;

		}
		else
		{
			attempts++;

			if (attempts < 3)
			{
				// Pin Attempts Alert
				cout << "INCORRECT PIN ENTERED.\nTry again. " << (3 - attempts) << " Attempt(s) left: ";
				cin >> pin;
			}
		}



		//Account locked message due to 3 incorrect attempts
		cout << "\n 3 INCORRECT ATTEMPTS. Access Denied! Your account is locked." << endl;

		return 0;
	}
}