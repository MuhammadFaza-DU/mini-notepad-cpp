#include <iostream>
#include <stack>
#include <string>
using namespace std;

const string SEPARATOR = "--------------------------------------------------";

// jenis aksi
enum ActionType{
    INSERT,
    DELETE
};

// keterangan aktivitas
struct Action{
    ActionType type;
    int linePos;
    string content;
    string tabName;
};

// llist baris pada tab
struct Baris{
    string text;
    Baris* next;
};

// llist tab
struct Tab{
    string name;
    Baris* head;
    stack<Action> undoStack;
    stack<Action> redoStack;
    Tab* next;
};

// llist untuk history
struct History{
    Action data;
    History* next;
};

// variabel global
Tab* currentTab = NULL;
History* historyHead = NULL;

void clearInput(){
    cin.ignore(1000, '\n');
}

void cls(){
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// buat mastiin bahwa input user benar
void pause(){
    cout << "\nTekan Enter...";
    cin.get();
}

// fungsi history
void addHistory(Action act){
    History* baru = new History{act, NULL};

    if(!historyHead){
        historyHead = baru;
    } 
    else{
        History* temp = historyHead;
        while (temp->next) temp = temp->next;
        temp->next = baru;
    }
}

// hitung jumlah baris buat ditampilin di buffer
int countBaris(Baris* head){
    int count = 0;
    while(head){
        count++;
        head = head->next;
    }
    return count;
}

// tampilan buffer
void displayBuffer(){
    cout << "\n[ISI BUFFER - " << currentTab->name << "]\n";
    Baris* temp = currentTab->head;

    if(!temp){
        cout << "(kosong)\n";
        return;
    }

    int no = 1;
    while (temp) {
        cout << no++ << " | " << temp->text << endl;
        temp = temp->next;
    }
    cout << "Total baris: " << no - 1 << endl;
}

// header
void printHeader(){
    cout << SEPARATOR << endl;
    cout << "TAB AKTIF: " << currentTab->name << endl;
    cout << SEPARATOR << endl;
}

// buat baris baru sesuai posisi input user
void insertBaris(){
    cls();
    printHeader();
    displayBuffer();

    int total = countBaris(currentTab->head);
    int pos;

    cout << "\nSisipkan di posisi (1 - " << total + 1 << "): ";
    cin >> pos;
    clearInput();

    if(pos < 1 || pos > total + 1){
        cout << "Posisi tidak valid!\n";
        return;
    }

    cout << "Masukkan teks: ";
    string teks;
    getline(cin, teks);

    Baris* baru = new Baris{teks, NULL};

    if(pos == 1){
        baru->next = currentTab->head;
        currentTab->head = baru;
    } 
    else{
        Baris* temp = currentTab->head;
        for (int i = 1; i < pos - 1; i++) temp = temp->next;
        baru->next = temp->next;
        temp->next = baru;
    }

    Action act = {INSERT, pos, teks, currentTab->name};
    currentTab->undoStack.push(act);
    while (!currentTab->redoStack.empty()) currentTab->redoStack.pop();
    addHistory(act);

    cout << "Berhasil insert.\n";
}

// delete baris sesuai input user
void deleteBaris(){
    cls();
    printHeader();
    displayBuffer();

    int total = countBaris(currentTab->head);
    if(total == 0){
        cout << "Kosong!\n";
        return;
    }

    int pos;
    cout << "\nHapus posisi: ";
    cin >> pos;
    clearInput();

    if(pos < 1 || pos > total){
        cout << "Posisi tidak valid!\n";
        return;
    }

    Baris* temp = currentTab->head;
    string deleted;

    if(pos == 1){
        currentTab->head = temp->next;
        deleted = temp->text;
        delete temp;
    } 
    else{
        Baris* prev = NULL;
        for(int i = 1; i < pos; i++){
            prev = temp;
            temp = temp->next;
        }
        prev->next = temp->next;
        deleted = temp->text;
        delete temp;
    }

    Action act = {DELETE, pos, deleted, currentTab->name};
    currentTab->undoStack.push(act);
    while(!currentTab->redoStack.empty()) currentTab->redoStack.pop();
    addHistory(act);

    cout << "Berhasil delete.\n";
}

void switchTab(){
    currentTab = currentTab->next;
}

void undoAction(){
    if(currentTab->undoStack.empty()){
        cout << "Tidak ada undo.\n";
        return;
    }

    Action act = currentTab->undoStack.top();
    currentTab->undoStack.pop();

    if(act.type == INSERT){
        int pos = act.linePos;
        Baris* temp = currentTab->head;

        if(pos == 1){
            currentTab->head = temp->next;
            delete temp;
        } 
        else{
            Baris* prev = NULL;
            for(int i = 1; i < pos; i++){
                prev = temp;
                temp = temp->next;
            }
            prev->next = temp->next;
            delete temp;
        }
    } 
    else{
        Baris* baru = new Baris{act.content, NULL};

        if(act.linePos == 1){
            baru->next = currentTab->head;
            currentTab->head = baru;
        } 
        else{
            Baris* temp = currentTab->head;
            for(int i = 1; i < act.linePos - 1; i++) temp = temp->next;
            baru->next = temp->next;
            temp->next = baru;
        }
    }

    currentTab->redoStack.push(act);
}

void redoAction(){
    if(currentTab->redoStack.empty()){
        cout << "Tidak ada redo.\n";
        return;
    }

    Action act = currentTab->redoStack.top();
    currentTab->redoStack.pop();

    if(act.type == INSERT){
        Baris* baru = new Baris{act.content, NULL};

        if(act.linePos == 1){
            baru->next = currentTab->head;
            currentTab->head = baru;
        } 
        else{
            Baris* temp = currentTab->head;
            for (int i = 1; i < act.linePos - 1; i++) temp = temp->next;
            baru->next = temp->next;
            temp->next = baru;
        }
    } 
    else{
        int pos = act.linePos;
        Baris* temp = currentTab->head;

        if(pos == 1){
            currentTab->head = temp->next;
            delete temp;
        } 
        else{
            Baris* prev = NULL;
            for (int i = 1; i < pos; i++) {
                prev = temp;
                temp = temp->next;
            }
            prev->next = temp->next;
            delete temp;
        }
    }

    currentTab->undoStack.push(act);
}

void showHistory(){
    cls();
    cout << SEPARATOR << endl;
    cout << "RIWAYAT EDIT\n";
    cout << SEPARATOR << endl;

    History* temp = historyHead;
    int no = 1;

    if(!temp){
        cout << "Kosong.\n";
    }

    while(temp){
        cout << no++ << ". [" << temp->data.tabName << "] "
             << (temp->data.type == INSERT ? "INSERT" : "DELETE")
             << " | Baris " << temp->data.linePos
             << " | \"" << temp->data.content << "\"\n";
        temp = temp->next;
    }
}

// hapus biar ga leak
void clearAll(){
    if(currentTab){
        Tab* start = currentTab;
        Tab* tempTab = start;

        do{
            Baris* b = tempTab->head;
            while(b){
                Baris* del = b;
                b = b->next;
                delete del;
            }

            Tab* delTab = tempTab;
            tempTab = tempTab->next;
            delete delTab;

        } while(tempTab != start);
    }

    while(historyHead){
        History* del = historyHead;
        historyHead = historyHead->next;
        delete del;
    }
}

void showMenu(){
    cls();
    printHeader();
    displayBuffer();

    cout << "\n1. Insert\n2. Delete\n3. Next Tab\n4. Undo\n5. Redo\n6. History\n0. Exit\n";
    cout << "Pilih: ";
}


int main(){
    cls();
    int n;
    cout << "Jumlah tab: ";
    cin >> n;
    clearInput();

    Tab* first = NULL;
    Tab* prev = NULL;

    for(int i = 1; i <= n; i++){
        Tab* baru = new Tab;
        baru->name = "Tab " + to_string(i);
        baru->head = NULL;
        baru->next = NULL;

        if (!first) first = baru;
        else prev->next = baru;

        prev = baru;
    }

    prev->next = first;
    currentTab = first;

    int pilih;
    do{
        showMenu();
        cin >> pilih;
        clearInput();

        switch(pilih){
            case 1: insertBaris(); pause(); break;
            case 2: deleteBaris(); pause(); break;
            case 3: switchTab(); break;
            case 4: undoAction(); pause(); break;
            case 5: redoAction(); pause(); break;
            case 6: showHistory(); pause(); break;
        }

    } while(pilih != 0);

    clearAll();
    cls();
    cout << "Sampai Jumpa Lagi ;)\n";
    return 0;
}