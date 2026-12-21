#include <iostream>
#include <string>
#include <fstream>
#include <chrono>
using namespace std;

struct Application {
    int applicationID;
    string studentName, documentType, status;
};

Application makeApplication(int id) {
    Application a;
    a.applicationID = id;
    a.studentName = "Student_" + to_string(id);
    a.documentType = (id % 2 == 0) ? "Equivalence" : "Attestation";
    a.status = "Submitted";
    return a;
}
void printApplication(const Application& a) {
    cout << "\nID: " << a.applicationID << "\nName: " << a.studentName
         << "\nDocument: " << a.documentType << "\nStatus: " << a.status << "\n";
}
void saveSampleCSV(int n) {
    ofstream f("ibcc_sample_50000.csv");
    f << "ApplicationID,StudentName,DocumentType,Status\n";
    for (int i=1;i<=n;i++) {
        Application a=makeApplication(i);
        f << a.applicationID << "," << a.studentName << "," << a.documentType << "," << a.status << "\n";
    }
}
string getStatus() {
    string s; cout << "New status (Submitted/Under Review/Approved/Rejected): ";
    getline(cin >> ws,s); return s;
}

class HashTable {
    struct Slot { Application x; int state; Slot():state(0){} }; // 0 empty, 1 full, 2 deleted
    Slot* table; int cap,count;
    int hash(int id)const{return static_cast<unsigned int>(id)%cap;}
    void rehash(){
        int oldCap=cap;Slot*old=table;cap=cap*2+1;table=new Slot[cap];count=0;
        for(int i=0;i<oldCap;i++)if(old[i].state==1)insert(old[i].x);
        delete[]old;
    }
public:
    HashTable(int c=101):cap(c),count(0){table=new Slot[cap];}
    ~HashTable(){delete[]table;}
    Application* search(int id){
        int start=hash(id);
        for(int i=0;i<cap;i++){int p=(start+i)%cap;if(table[p].state==0)return NULL;if(table[p].state==1&&table[p].x.applicationID==id)return &table[p].x;}
        return NULL;
    }
    bool insert(const Application&a){
        if(search(a.applicationID))return false;
        if((count+1)*10>=cap*7)rehash();
        int start=hash(a.applicationID),deleted=-1;
        for(int i=0;i<cap;i++){int p=(start+i)%cap;
            if(table[p].state==2&&deleted==-1)deleted=p;
            if(table[p].state==0){if(deleted!=-1)p=deleted;table[p].x=a;table[p].state=1;count++;return true;}
        }
        if(deleted!=-1){table[deleted].x=a;table[deleted].state=1;count++;return true;}return false;
    }
    bool update(int id,const string&s){Application*a=search(id);if(!a)return false;a->status=s;return true;}
    bool remove(int id){
        int start=hash(id);for(int i=0;i<cap;i++){int p=(start+i)%cap;if(table[p].state==0)return false;
            if(table[p].state==1&&table[p].x.applicationID==id){table[p].state=2;count--;return true;}}
        return false;
    }
    void display()const{bool any=false;for(int i=0;i<cap;i++)if(table[i].state==1){printApplication(table[i].x);any=true;}if(!any)cout<<"No applications.\n";}
    long long memory()const{return 1LL*cap*sizeof(Slot);}
};

void benchmark(){
    int sizes[]={10000,25000,50000,100000};ofstream f("benchmark_hash.csv");
    f<<"Records,Insert_ms,Search_10000_ms,Update_10000_ms,Delete_10000_ms,EstimatedMemory_Bytes\n";
    for(int n:sizes){
        HashTable d(n*2+1);auto t=chrono::steady_clock::now();for(int i=1;i<=n;i++)d.insert(makeApplication(i));
        auto e=chrono::steady_clock::now();double ins=chrono::duration<double,milli>(e-t).count();
        t=chrono::steady_clock::now();for(int i=1;i<=10000;i++)d.search((i*7)%n+1);
        e=chrono::steady_clock::now();double sea=chrono::duration<double,milli>(e-t).count();
        t=chrono::steady_clock::now();for(int i=1;i<=10000;i++)d.update((i*7)%n+1,"Under Review");
        e=chrono::steady_clock::now();double upd=chrono::duration<double,milli>(e-t).count();
        t=chrono::steady_clock::now();for(int i=1;i<=10000;i++)d.remove(i);
        e=chrono::steady_clock::now();double del=chrono::duration<double,milli>(e-t).count();
        f<<n<<","<<ins<<","<<sea<<","<<upd<<","<<del<<","<<d.memory()<<"\n";
        cout<<"Finished hash benchmark for "<<n<<" records.\n";
    }cout<<"Saved benchmark_hash.csv\n";
}
int main(){
    HashTable db(100003);saveSampleCSV(50000);for(int i=1;i<=50000;i++)db.insert(makeApplication(i));int c;
    do{
        cout<<"\n=== IBCC TRACKING - DS3 OPEN ADDRESSING HASH TABLE ===\n1 Add\n2 Search\n3 Update status\n4 Delete\n5 Display all\n6 Benchmark\n7 Exit\nChoice: ";
        if(!(cin>>c)){cin.clear();cin.ignore(10000,'\n');c=0;}
        if(c==1){Application x;cout<<"ID: ";cin>>x.applicationID;cout<<"Student name: ";getline(cin>>ws,x.studentName);cout<<"Document type: ";getline(cin,x.documentType);cout<<"Status: ";getline(cin,x.status);cout<<(db.insert(x)?"Added.\n":"ID already exists.\n");}
        else if(c==2){int id;cout<<"ID: ";cin>>id;Application*a=db.search(id);if(a)printApplication(*a);else cout<<"Not found.\n";}
        else if(c==3){int id;cout<<"ID: ";cin>>id;cout<<(db.update(id,getStatus())?"Updated.\n":"Not found.\n");}
        else if(c==4){int id;cout<<"ID: ";cin>>id;cout<<(db.remove(id)?"Deleted.\n":"Not found.\n");}
        else if(c==5)db.display();else if(c==6)benchmark();else if(c==7)cout<<"Goodbye.\n";else if(c!=0)cout<<"Invalid choice.\n";
    }while(c!=7);
}
