#include <iostream>
#include <string>
#include<fstream>

using namespace std;

struct transaction {
    string date;
    string category;
    double amount;
};

//Functions prototypes

void addIncome(transaction transactions[], int& count, int size);
void addExpense(transaction transactions[], int& count, int size);
void categorizeTransaction(transaction transactions[], int& count, int size);
void editTransaction(transaction transactions[], int& count, int size);
void viewAllTransactions(transaction transactions[], int& count, int size);
void deleteTransaction(transaction transactions[], int& count, int size);
void findTransactions(const transaction transactions[], int count);
void savetransaction(transaction transactions[], int count, int size);



int main() {

    int size, count = 0; // count represents te index of transactions added

    cout << "Enter number of transactions" << endl;
    cin >> size;
    while (size <= 0) {
        cout << "Please enter a positive  number " << endl;
        cout << "Enter number of transactions" << endl;
        cin >> size;
    }

    transaction* dtransactions = new transaction[size]; // dynamic array to give flexibility to use to decide the size


    int user_options;


    //Displaying all options
    cout << "Welcome to out Budget Tracking Program: " << endl;
    cout << "Please Enter the operation number you want:  " << endl;
    cout << "1.Adding Income " << endl;
    cout << "2.Adding Expense" << endl;
    cout << "3.Editing an existing transaction" << endl;
    cout << "4.View All Transactions from files" << endl;
    cout << "5.Delete an existing transaction" << endl;
    cout << "6.Search Transaction" << endl;

    do {

        cout << "Enter the numeric option you need:" << endl; //Allowing the user to select the option they need
        cin >> user_options;

        //using a switch case in order to call functions relative to the user's choice
        switch (user_options) {
        case 1:
            addIncome(dtransactions, count, size);
            break;
        case 2:
            addExpense(dtransactions, count, size);
            break;
        case 3:
            editTransaction(dtransactions, count, size);
            break;
        case 4:
            viewAllTransactions(dtransactions, count, size);
            break;
        case 5:
            deleteTransaction(dtransactions, count, size);
            break;
        case 6:
            findTransactions(dtransactions, count);
            break;
        case 7:
            break;
        default:
            cout << "Invalid option,try again " << endl;
        }

        cout << "If you would like to exit enter 7 " << endl;

    } while (user_options != 7); // Loop until input is seven

}

void categorizeTransaction(transaction transactions[], int& count, int size)
{
    cout << "Enter transaction category: " << endl; // saving the category for each transaction when called inside another functions
    cin >> transactions[count].category;
}

void addIncome(transaction transactions[], int& count, int size)
{
    if (count < size) {
        cout << "Enter date (YYYY-MM-DD): ";
        cin >> transactions[count].date;

        cout << "Enter amount: $";
        cin >> transactions[count].amount;

        categorizeTransaction(transactions, count, size);
        ++count;
        cout << "Income added successfully." << endl;
        savetransaction(transactions, count, size);
    }
    else {
        cout << "Sorry, number of maximum transactions reached." << endl;
    }
}

void addExpense(transaction transactions[], int& count, int size)
{
    if (count > size) {
        cout << "Sorry, number of maximum transactions reached." << endl; // checking if there is still memory left to add another transaction
    }
    else
    {
        //throuhout the upcoming lines we ask the user for the details concerning the transaction to be added
        //using the counter number to change the data of that index inside the array
        cout << "Enter date (YYYY-MM-DD): ";
        cin >> transactions[count].date;

        cout << "Enter amount: $";
        cin >> transactions[count].amount;

        categorizeTransaction(transactions, count, size);
        count++;
        cout << "Expense added successfully." << endl;
        savetransaction(transactions, count, size);


    }
}

void editTransaction(transaction transactions[], int& count, int size)
{
    cout << "Please Enter the number of the transaction: " << endl; //asking the user for the location of transaction he needs to edit
    int Index;
    cin >> Index;
    int transIndex = Index - 1;

    if (transIndex > count) {

        cout << "Sorry, Invalid Index entered." << endl; // checking if the index entered is valid or if it's over the number of transactions entered
    }
    else
    {
        //throughout the upcoming lines we ask the user for the details concerning the transaction to be editted
        //using the index entered to change the data of that index inside the array

        cout << "Enter transaction date: " << endl; // saving date of transaction 
        cin >> transactions[transIndex].date;

        categorizeTransaction(transactions, transIndex, size); // calling function to categorize the transaction

        cout << "Enter amount in $: " << endl; //saving amount of the transaction
        cin >> transactions[transIndex].amount;

        cout << "Transaction was edited successfully." << endl; // Indication for the user that the proccess was successful
        savetransaction(transactions, count, size); // saving transaction to file
    }
}

void viewAllTransactions(transaction transactions[], int& count, int size)
{
    //count is variable contining number of transactions

    //if no tranaction or if there is
    if (count == 0) {
        cout << "No transactions even done to show" << endl;
        return;
    }
    cout << "All Transactions:" << endl;
    for (int i = 0; i < count; i++) {
        //tranaction i+1 not i because first transaction is 0 not 1
        //displaying data
        cout << i + 1 << ". Date: " << transactions[i].date << ", Category: " << transactions[i].category << ", Amount: $" << transactions[i].amount << endl;
    }
}

void deleteTransaction(transaction transactions[], int& count, int size)
{
    int index;
    cout << "Enter the index of the transaction you want to delete: ";
    cin >> index;
    //if again  within valid input between 0 and count-1
    if (index >= 1 && index <= count) {
        //looping from index of the transaction you want to delete upto the transaction after
        for (int i = index - 1; i < count - 1; i++) {
            //Shifting the transaction of the next transaction within the current deleted one 
            //so the new deleted one is not existing anymore being replaced therfore deleted
            transactions[i] = transactions[i + 1];
        }
        //Decrementing the transaction number so it can be replaced in the trancation count 
        // so no trnasactions are deleted
        count--;
        //showing transaction was done successfully
        cout << "You have just deleted the transaction of index:  " << index << endl;
        savetransaction(transactions, count, size);
    }
    else {
        cout << "Index is not within the range of transactions,so invalid input" << endl;
    }
}
//A function that is called whenever the user enters
void findTransactions(const transaction transactions[], int count) {
    string searchCategory;
    cout << "Please enter the search category" << endl;
    cin >> searchCategory;
    //initialising the boolean variable to 0/false because element is not yet found
    bool found = false;
    for (int i = 0; i < count; ++i) {
        //Loopinf on all transactions to see if it's found then convert the boolean variable to true so the element is found
        if (transactions[i].category == searchCategory) {
            cout << "Date: " << transactions[i].date << ", Amount: $" << transactions[i].amount << endl;
            found = true;
        }
    }
    //If the transaction is not found there is a cout that th e transaction was not found
    if (!found) {
        cout << "No transactions found in category: " << searchCategory << endl;
    }
}

void savetransaction(transaction transactions[], int count, int size)
{
    fstream outFile("transactions.txt", ios::out | ios::app);
    if (!outFile.fail()) {
        for (int i = 0; i < count; ++i) {
            outFile << transactions[i].date << " " << transactions[i].category << " " << transactions[i].amount << endl;

        }
        outFile << endl;
        outFile.close();
        cout << "Transactions saved successfully." << endl;
    }
    else {
        cout << "Unable to save transactions to file." << endl;
    }
}
