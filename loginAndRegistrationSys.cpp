#include<iostream>
#include<fstream>
using namespace std;

void registration();
void login();

int main(){

int choice;

    while (true){
        cout<<"1.Registration\n2.Login\n3.Exit\nEnter your Choice: ";
        cin>>choice;
        cin.ignore();

        switch(choice){
            case 1:
                registration();
                break;

            case 2:
                login();
                break;

            case 3:
                cout<<"Exiting Program..."<<endl;
                return 0;

            default:
                cout<<"Invalid Input!!!"<<endl;
                break;
        }
    }

    return 0;
}

void registration(){
    string username, password;

    while (true) {
        cout << "Enter Your Username: ";
        getline(cin, username);

        if (username.empty()) {
            cout << "Username can't be empty! Try again.\n";
            continue;
        }

        // Check if username already exists
        bool exists = false;
        string file_user, file_pass;
        ifstream readFile("users.txt");
        while (getline(readFile, file_user) && getline(readFile, file_pass)) {
            if (file_user == username) {
                exists = true;
                break;
            }
        }
        readFile.close();

        if (exists) {
            cout << "Username already exists! Try a different one.\n";
            continue;
        }

        cout << "Enter Your Password: ";
        getline(cin, password);

        if (password.empty()) {
            cout << "Password can't be empty! Try again.\n";
            continue;
        }

        // Append new username and password to file
        ofstream usersFile("users.txt", ios::app);
        usersFile << username << "\n" << password << "\n";
        usersFile.close();

        cout << "Registration Successful!\n";
        break;
    }
}

void login(){
    string username, password;
    string file_user, file_pass;
    bool found=false;

    cout<<"Enter Username: ";
    getline(cin, username);
    cout<<"Enter Password: ";
    getline(cin, password);

    ifstream readFile("users.txt");
    while (getline(readFile, file_user) && getline(readFile, file_pass)) {
        if (file_user == username && file_pass == password) {
            found=true;
            break;
        }
    }
    readFile.close();

    if (found) {
        cout<<"Login Successful! Welcome "<<username<<"!\n";
    } else {
        cout<<"Invalid Username or Password!\n";
    }
}
