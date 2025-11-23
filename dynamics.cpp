#include<iostream>
using namespace std;
struct Account{
    string id;
    string balance;
};
void input(Account *accountHolders, int n){
    cout << endl;
    cout << "Enter Account Holders Details => " << endl;
    cout << "==========================================" << endl;
    for (int i = 0; i < n; i++){
        cout << "Enter " << i + 1 << " Holder Details => " << endl;
        cout << "---------------------------------------" << endl;
        cout << "Enter ID : ";
        cin >> accountHolders[i].id;
        cout << "Enter Balance : ";
        cin >> accountHolders[i].balance;
        cout << endl;
    }
}
void print(Account *accountHolders, int n){
    cout << "     Account Holders Details => " << endl;
    cout << "==========================================" << endl;
        for (int i = 0; i < n; i++){
        cout << "\t" << i + 1 << " Holder Details => " << endl;
        cout << "---------------------------------------" << endl;
        cout << "\tID    : " << accountHolders[i].id << endl;
        cout << "\tBalance : " << accountHolders[i].balance<<endl;
        cout << endl;
    }
}
int main(){
    cout << endl;
    int size;
    cout << "Enter size of account holders : ";
    cin >> size;
    Account *accountHolders = new Account[size];
    input(accountHolders, size);
    print(accountHolders, size);
    return 0;
}