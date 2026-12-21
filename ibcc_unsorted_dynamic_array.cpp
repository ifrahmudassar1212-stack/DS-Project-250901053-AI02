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

class UnsortedDynamicArray {
    Application* a; int n, cap;
    void grow() {
        cap *= 2; Application* b=new Application[cap];
        for(int i=0;i<n;i++) b[i]=a[i];
        delete[] a; a=b;
    }
public:
    UnsortedDynamicArray():n(0),cap(10){a=new Application[cap];}
    ~UnsortedDynamicArray(){delete[] a;}
    int search(int id) const {for(int i=0;i<n;i++) if(a[i].applicationID==id)return i; return -1;}
    bool insert(const Application& x) {
        if(search(x.applicationID)!=-1)return false;
        if(n==cap)grow(); a[n++]=x; return true;
    }
    bool update(int id,const string& s){int i=search(id);if(i<0)return false;a[i].status=s;return true;}
    bool remove(int id){int i=search(id);if(i<0)return false;for(int j=i;j<n-1;j++)a[j]=a[j+1];--n;return true;}
    void display()const{if(!n)cout<<"No applications.\n";for(int i=0;i<n;i++)printApplication(a[i]);}
    long long memory()const{return 1LL*cap*sizeof(Application);}
};

void benchmark() {
    int sizes[]={10000,25000,50000,100000}; ofstream f("benchmark_array.csv");
    f<<"Records,Insert_ms,Search_10000_ms,Update_10000_ms,Delete_10000_ms,EstimatedMemory_Bytes\n";
    for(int n:sizes) {
        UnsortedDynamicArray d;
        auto t=chrono::steady_clock::now(); for(int i=1;i<=n;i++)d.insert(makeApplication(i));
        auto e=chrono::steady_clock::now(); double ins=chrono::duration<double,milli>(e-t).count();
        t=chrono::steady_clock::now();for(int i=1;i<=10000;i++)d.search((i*7)%n+1);
        e=chrono::steady_clock::now();double sea=chrono::duration<double,milli>(e-t).count();
        t=chrono::steady_clock::now();for(int i=1;i<=10000;i++)d.update((i*7)%n+1,"Under Review");
        e=chrono::steady_clock::now();double upd=chrono::duration<double,milli>(e-t).count();
        t=chrono::steady_clock::now();for(int i=1;i<=10000;i++)d.remove(i);
        e=chrono::steady_clock::now();double del=chrono::duration<double,milli>(e-t).count();
        f<<n<<","<<ins<<","<<sea<<","<<upd<<","<<del<<","<<d.memory()<<"\n";
        cout<<"Finished array benchmark for "<<n<<" records.\n";
    }
    cout<<"Saved benchmark_array.csv\n";
}
int main() {
    UnsortedDynamicArray db; saveSampleCSV(50000);
    for(int i=1;i<=50000;i++)db.insert(makeApplication(i));
    int c;
    do {
        cout<<"\n=== IBCC TRACKING - DS1 UNSORTED ARRAY ===\n1 Add\n2 Search\n3 Update status\n4 Delete\n5 Display all\n6 Benchmark\n7 Exit\nChoice: ";
        if(!(cin>>c)){cin.clear();cin.ignore(10000,'\n');c=0;}
        if(c==1){Application x;cout<<"ID: ";cin>>x.applicationID;cout<<"Student name: ";getline(cin>>ws,x.studentName);cout<<"Document type: ";getline(cin,x.documentType);cout<<"Status: ";getline(cin,x.status);cout<<(db.insert(x)?"Added.\n":"ID already exists.\n");}
        else if(c==2){int id;cout<<"ID: ";cin>>id;int p=db.search(id);if(p<0)cout<<"Not found.\n";else cout<<"Found at array index "<<p<<".\n";}
        else if(c==3){int id;cout<<"ID: ";cin>>id;cout<<(db.update(id,getStatus())?"Updated.\n":"Not found.\n");}
        else if(c==4){int id;cout<<"ID: ";cin>>id;cout<<(db.remove(id)?"Deleted.\n":"Not found.\n");}
        else if(c==5)db.display(); else if(c==6)benchmark(); else if(c==7)cout<<"Goodbye.\n"; else if(c!=0)cout<<"Invalid choice.\n";
    }while(c!=7);
}
