#include<iostream>
#include<vector>
#include<string>
using namespace std;
class bank;
class bankAccount{
    private:
    int accNumber;
    int balance;
    string name;
    int pin;
    public:
    bankAccount(int accNo, string n, int b, int p){
        accNumber=accNo;
        balance=b;
        name=n;
        pin=p;
    }
    vector<string>Transactions;
    int getaccNumber(){
        return accNumber;
    }
    string getName(){
        return name;
    }
    int getBalance(){
        return balance;
    }
    
    void setBalance(int b){
        balance= b;
    }
    int getPin(){
        return pin;
    }
    void deposit(){
        int amount;
        while(true){
            cout<<"enter amount to deposit"<<endl;
            cin>>amount;
            if(amount<=0){
                cout<<"enter valid amount number"<<endl;
                continue;
            }
            else{
                balance=balance+amount;
                Transactions.push_back("Deposited"+ to_string(amount));
                cout<<"tour current balance is"<<balance<<endl;
                break;
            }


        }

    }
    void withdraw(){
        int amount;
        while(true){
            cout<<"enter amount to withdraw"<<endl;
            cin>>amount;
            if(amount<=0){
                cout<<"enter valid amount to withdraw"<<endl;
                continue;
            }
            else if(amount>balance){
                cout<<"insufficient balance"<<endl;
                break;

            }
            else{
                balance=balance-amount;
                Transactions.push_back("Withdrawn:"+ to_string(amount));
                cout<<"your current balance is"<<balance<<endl;
                break;
            }
            
        }
        
    }
    void checkBalance(){
        cout<<"your balance is"<<balance<<endl;
        
    }
    void displayDetails(){
        cout<<"Account holder's name: "<<name<<endl;
        cout<<"Account numner: "<<accNumber<<endl;
        cout<<"Bank balance: "<<balance<<endl;
    }
    void changeName(){
        cout<<"your current name is: "<<name<<endl;
        string newName;
        cout<<"enter new name"<<endl;
        cin>>newName;
        name=newName;
        cout<<"your name changed to: "<<name<<endl;
    }
    void showTransactions(){
        if(Transactions.empty()){
            cout<<"No transaction history available"<<endl;
        }
        else{
            cout<<"transaction history is: "<<endl;
        for(int i=0; i<Transactions.size(); i++){
            cout<<Transactions[i]<<endl;
            
            }
        }
    }
    
    

    void logout(){
    
        cout<<"thankyou!! visit again"<<endl;
    }
   
    void bankMenu(){
        int choice;
        choice=0;
        while(choice!=7){
            cout<<"Bank menu are"<<endl;
            cout<<"1.diposit"<<endl;
            cout<<"2.withdraw"<<endl;
            cout<<"3.checkbalance"<<endl;
            cout<<"4.displayDetails"<<endl;
            cout<<"5.changeName"<<endl;
            cout<<"6.showTransactions"<<endl;
            cout<<"7.logout"<<endl;
            cout<<"enter your choice"<<endl;
            cin>>choice;
            switch(choice){
                case 1:
                    deposit();
                    break;
                case 2:
                    withdraw();
                    break;
                case 3:
                    checkBalance();
                    break;
                case 4:
                    displayDetails();
                    break;
                case 5:
                    changeName();
                    break;
                case 6:
                    showTransactions();
                    break;
                case 7:
                    cout<<"tankyou!! visit again"<<endl;
                    break;
            
                default:
                    cout<<"invalid choice"<<endl;
                    break;
            }
        }
    }
};
class bank{
    public:
    vector<bankAccount>Accounts;
    bank(){
    Accounts.push_back(bankAccount(101, "Riya", 5000, 1234));
    Accounts.push_back(bankAccount(102, "kalpita", 8000, 2345));
    Accounts.push_back(bankAccount(103, "Om", 10000, 3456));
    }
    void createAccount(){

        int accNo;
        while(true){
            
            cout<<"enter 3 digit account number"<<endl;
            cin>>accNo;
            int temp = accNo;
            int count = 0;
        while(temp > 0){
            temp = temp / 10;
            count++;
        }

        if(count != 3){
            cout<<"invalid account number"<<endl;
            continue;
        }
        else{

        int found = 0;

        for(int i=0; i<Accounts.size(); i++){
            if(accNo == Accounts[i].getaccNumber()){
                found = 1;
                break;
            }
        }

        if(found == 1){
            cout<<"account number already taken"<<endl;
            cout<<"please enter a different account number"<<endl;
            continue;
        }

        cout<<"account number saved"<<endl;
        break;
        }
    }
        string n;
        cout<<"enter the name of account holder"<<endl;
        cin>>n;
        int p;
        cout<<"create 4-digit pin"<<endl;
        cin>>p;
        if(p<1000 || p>9999){
            cout<<"pin must contain 4-digits"<<endl;
            return;
        }
        int b=0;
        bankAccount newAccount(accNo, n, b, p);
        Accounts.push_back(newAccount);
        cout<<"account created successfully"<<endl;
        cout<<"your initial bank balance is 0"<<endl;
    }
    void openAccount(){
            int accNo;
            int accPin;
            cout<<"enter account number"<<endl;
            cin>>accNo;
            for(int i=0; i<Accounts.size(); i++){
                
                if(Accounts[i].getaccNumber()==accNo){
                    int attempts=3;
                    while(attempts>0){
                        cout<<"enter your pin"<<endl;
                        cin>>accPin;
                    if(accPin==Accounts[i].getPin()){
                        cout<<"Login successfull!!!"<<endl;
                        Accounts[i].bankMenu();
                        
                        return;
                    }
                    else{
                        attempts--;
                        cout<<"incorrect pin!!"<<endl;
                        cout<<"attempts left "<<attempts<<endl;
                    }
                }
                cout<<"login failed!! too many attempts"<<endl;
                return;
            }
        }
        cout<<"account not found"<<endl;
    }
    void transferMoney() {
    int senderAccNO;
    int receiverAccNo;
    int enteredPin;
    int amount;

    // Sender account
    while(true) {
        cout << "Enter sender's account number: ";
        cin >> senderAccNO;

        for(int i = 0; i < Accounts.size(); i++) {

            if(Accounts[i].getaccNumber() == senderAccNO) {

                int attempts = 3;

                while(attempts > 0) {
                    cout << "Enter sender's PIN: ";
                    cin >> enteredPin;

                    if(Accounts[i].getPin() == enteredPin) {
                        cout << "Sender verified successfully!" << endl;
                        break;
                    }
                    else {
                        attempts--;
                        cout << "Incorrect PIN! Attempts left: "
                             << attempts << endl;
                    }
                }

                if(attempts == 0) {
                    cout << "Login failed!" << endl;
                    return;
                }

                // Receiver account
                while(true) {
                    cout << "Enter receiver's account number: ";
                    cin >> receiverAccNo;

                    if(senderAccNO == receiverAccNo) {
                        cout << "Cannot transfer to the same account!" << endl;
                        continue;
                    }

                    for(int j = 0; j < Accounts.size(); j++) {

                        if(Accounts[j].getaccNumber() == receiverAccNo) {

                            // Transfer amount
                            while(true) {
                                cout << "Enter amount to transfer: ";
                                cin >> amount;

                                if(amount > 0 &&
                                   amount <= Accounts[i].getBalance()) {
                                    break;
                                }
                                else {
                                    cout << "Invalid amount or insufficient balance!" << endl;
                                }
                            }

                            Accounts[i].setBalance(
                                Accounts[i].getBalance() - amount
                            );
                            Accounts[i].Transactions.push_back("Transferred" + to_string(amount));

                            Accounts[j].setBalance(
                                Accounts[j].getBalance() + amount
                            );
                            Accounts[j].Transactions.push_back("Received"+ to_string(amount));

                            cout << "Money transferred successfully!" << endl;

                            cout << "Sender's new balance: "
                                 << Accounts[i].getBalance() << endl;

                            cout << "Receiver's new balance: "
                                 << Accounts[j].getBalance() << endl;

                            return;
                        }
                    }

                    cout << "Receiver account not found! Try again." << endl;
                }
            }
        }

        cout << "Sender account not found! Try again." << endl;
    }
}
void deleteAccount(){
        int delete_acc;
        cout<<"enter account number to delete"<<endl;
        cin>>delete_acc;
        for(int i=0; i<Accounts.size(); i++){
            if(delete_acc==Accounts[i].getaccNumber()){
                Accounts.erase(Accounts.begin()+i);
                cout<<"account deleted successfully"<<endl;
                return;
            }
        }
                cout<<"account not found"<<endl;
    }    
    


    
            
        
    void bankMenu() {
        int choice;
        choice=0;
        while(choice!=5){
            cout<<"1.create new account"<<endl;
            cout<<"2.open existing account"<<endl;
            cout<<"3.transfer money"<<endl;
            cout<<"4.delete account"<<endl;
            cout<<"5.exit from bank menu"<<endl;
            cout<<"enter choice"<<endl;
            cin>>choice;
            switch(choice){
                case 1:
                createAccount();
                break;
                case 2:
                openAccount();
                break;
                case 3:
                transferMoney();
                break;
                case 4:
                deleteAccount();
                break;
                case 5:
                cout<<"thankyou!! visit again"<<endl;
                break;
                default:
                cout<<"invalid choice"<<endl;
            }
        }
    }
};


   
        

int main(){
    bank b;
    b.bankMenu();
    return 0;
}

        
    





            
