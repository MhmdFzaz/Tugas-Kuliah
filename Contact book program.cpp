#include <iostream>
#include <iomanip>
#include <string>
#include <stdlib.h>
#include <fstream>
#include <cctype>

using namespace std;
struct PhoneBook
{
string name;
string address;
string number;
};
// ukuran array
const int SIZE = 100;
// counter, menghitung jumlah data yang tersimpan
int counter = 0;
// array untuk menyimpan data
PhoneBook pb[SIZE];
void add_contact();
void search_contact();
void show_contact();
void simpan_contact(string name, string address, string number);
void edit_contact();
int load_contact();
char get_menu();

string tolowercase(const string& str) {
    string result = str;
    for (size_t i = 0; i < result.length(); ++i) {
        result[i] = tolower(result[i]);
    }
    return result;
}


int main()
{
counter = load_contact();

while(true)
{
char select = get_menu();
if(select == '1')
add_contact();
else if(select == '2')
show_contact();
else if(select == '3')
search_contact();
else if(select == '4')
edit_contact();
else if(select == '5')
break;
}
return 0;
}

char get_menu()
{

system("cls");
cout << "Phone Book\n";
cout << " [1] Add Contact\n";
cout << " [2] Show Contact\n";
cout << " [3] Search Contact\n";
cout << " [4] Edit Contact\n";
cout << " [5] Exit\n";
cout << "Select: ";
string sel;
getline(cin, sel);
return sel[0]; // hanya mengambil karakter ke-0
}

void add_contact()
{
system("cls");
cout << "Add New Contact\n";
cout << "- Name : ";
getline(cin, pb[counter].name);
cout << "- Address: ";
getline(cin, pb[counter].address);
cout << "- Phone : ";
getline(cin, pb[counter].number);
++counter;
simpan_contact(pb[counter-1].name, pb[counter-1].address, pb[counter-1].number);
cout << "\nContact Berhasil Disimpan";
}
void show_contact()
{
system("cls");
cout << "Show Contact\n";
cout << "--------------------------------------------------------------\n";
cout << setw(4) << "#";
cout << setw(15) << "Name";
cout << setw(30) << "Address";
cout << setw(13) << "Number";
cout << endl;
cout << "--------------------------------------------------------------\n";
for(int i = 0; i < counter; ++i)
{
cout << setw(4) << i + 1;
cout << setw(15) << pb[i].name;
cout << setw(30) << pb[i].address;
cout << setw(13) << pb[i].number;
cout << endl;
}
cout << "--------------------------------------------------------------\n";
system("pause");
}

void simpan_contact(string name, string address, string number)
{
    ofstream file("phonebook.txt");
    if (!file) {
        cout << ">> Gagal membuka file untuk menyimpan data.\n";
         return;
}
    for (int i = 0; i < counter; ++i) {
        file << pb[i].name << "|";
        file << pb[i].address << "|";
        file << pb[i].number << endl;
    }
    file.close();
}

int load_contact()
{
    ifstream file("phonebook.txt");
    if (!file) {
        cout << ">> File tidak ditemukan, mulai dengan data kosong.\n";
        return 0;
    }
    int count = 0;
    string line;
    while (getline(file, line)) {
        size_t pos1 = line.find("|");
        size_t pos2 = line.find("|", pos1 + 1);
        pb[count].name = line.substr(0, pos1);
        pb[count].address = line.substr(pos1 + 1, pos2 - pos1 - 1);
        pb[count].number = line.substr(pos2 + 1);
        ++count;
    }
    file.close();
    return count;
}

void search_contact()
{
    system("cls");
    cout << "Search Contact\n";
    cout << "Enter name to search: ";
    string search_name;
    getline(cin, search_name);
    search_name = tolowercase(search_name);
    bool found = false;
    for (int i = 0; i < counter; ++i) {
        if (tolowercase(pb[i].name) == search_name) {
            cout << "Contact Found:\n";
            cout << "Name: " << pb[i].name << endl;
            cout << "Address: " << pb[i].address << endl;
            cout << "Phone: " << pb[i].number << endl;
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "\nContact tidak ditemukan.";
    }
    system("pause");
}

void edit_contact()
{
    system("cls");
    cout << "Edit Contact\n";
    cout << "Enter Contact to edit: ";
    string search_name;
    getline(cin, search_name);
    search_name = tolowercase(search_name);
    bool found = false;
    for (int i = 0; i < counter; ++i) {
        if (tolowercase(pb[i].name) == search_name) {
            cout << "Contact Found:\n";
            cout << "Name: " << pb[i].name << endl;
            cout << "Address: " << pb[i].address << endl;
            cout << "Phone: " << pb[i].number << endl;

            cout << "Enter new name: ";
            getline(cin, pb[i].name);
            cout << "Enter new address: ";
            getline(cin, pb[i].address);
            cout << "Enter new phone: ";
            getline(cin, pb[i].number);

            simpan_contact(pb[i].name, pb[i].address, pb[i].number);
            cout << "\nContact berhasil diperbarui.";
            found = true;
            break;
        }
    }
    if (!found) {
        cout << "\nContact tidak ditemukan.";
    }
    system("pause");
}
