#include <iostream>
#include <string>
using namespace std;

class Entry {
    string name;
    string id;
    int age;
    Entry* next;
public:
    Entry(string name, string id, int age) {
        this->name = name;
        this->id = id;
        this->age = age;
        this->next = NULL;
    }
    string getName() {return name;}
    string getId() {return id;}
    int getAge() {return age;} 
    Entry* getNext() {return next;}
    void setNext(Entry* n) {next = n;}
};

class HashMap {
Entry** table;
int size;

public:
    HashMap(int size) {
        this->size = size;
        table = new Entry*[size];
        for (int i = 0; i < size; i++) {
            table[i] = NULL;
        }
    }


    unsigned long hash(string str) {
        const char* cstr = str.c_str();
        unsigned long hash = 5381;
        int c;
        while ((c = *cstr++)) {
            hash = hash * 33 + c;
        }
        return hash;
    }


    void put(Entry* e) {
        int index = hash(e->getId()) % size;
        e->setNext(table[index]);
        table[index] = e;
    }


    Entry* get(string key) {
        int index = hash(key) % size;
        Entry* current = table[index];
        while (current != nullptr) {
            if(current->getId() == key) {
                return current;
                current = current->getNext();
            }

        }

        return NULL;
    }


    ~HashMap() {
        for (int i = 0; i < size; i++) {
            Entry* current = table[i];
            while (current != nullptr) {
                Entry* temp = current;
                current = current->getNext();
                delete temp;
            }
        }
        delete[] table;
    }




};


int main () {
    int n;
    cin >> n;

    HashMap map(10007);

    for (int i = 0; i < n; i++) {
        string name, id;
        int age;
        cin >> name >> id >> age;
        Entry* e = new Entry(name, id, age);
        map.put(e);
    }

    string searchId;
    cin >> searchId;

    Entry* result = map.get(searchId);
    if(result != NULL) {
    cout<< result->getName() << " " 
        << result ->getId() << " " 
        << result->getAge() << endl;


    } else {
        cout << "The student does not exist in the system." << endl;
    
    }


    return 0;
}

