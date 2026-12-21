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

class AVLTree {
    struct Node { Application x; Node *l,*r; int h; Node(const Application& a):x(a),l(NULL),r(NULL),h(1){} };
    Node* root;
    int height(Node*n)const{return n?n->h:0;}
    int mx(int a,int b)const{return a>b?a:b;}
    int bal(Node*n)const{return n?height(n->l)-height(n->r):0;}
    void fix(Node*n){n->h=1+mx(height(n->l),height(n->r));}
    Node* rightRotate(Node*y){Node*x=y->l;Node*t=x->r;x->r=y;y->l=t;fix(y);fix(x);return x;}
    Node* leftRotate(Node*x){Node*y=x->r;Node*t=y->l;y->l=x;x->r=t;fix(x);fix(y);return y;}
    Node* balanceNode(Node*n){
        if(!n)return n;fix(n);int b=bal(n);
        if(b>1){if(bal(n->l)<0)n->l=leftRotate(n->l);return rightRotate(n);}
        if(b< -1){if(bal(n->r)>0)n->r=rightRotate(n->r);return leftRotate(n);}
        return n;
    }
    Node* add(Node*n,const Application&a,bool&ok){
        if(!n){ok=true;return new Node(a);}
        if(a.applicationID<n->x.applicationID)n->l=add(n->l,a,ok);
        else if(a.applicationID>n->x.applicationID)n->r=add(n->r,a,ok);
        else {ok=false;return n;} return balanceNode(n);
    }
    Node* find(Node*n,int id)const{if(!n||n->x.applicationID==id)return n;return id<n->x.applicationID?find(n->l,id):find(n->r,id);}
    Node* minNode(Node*n)const{while(n&&n->l)n=n->l;return n;}
    Node* erase(Node*n,int id,bool&ok){
        if(!n)return NULL;
        if(id<n->x.applicationID)n->l=erase(n->l,id,ok);
        else if(id>n->x.applicationID)n->r=erase(n->r,id,ok);
        else{
            ok=true;
            if(!n->l||!n->r){Node*t=n->l?n->l:n->r;delete n;return t;}
            Node*t=minNode(n->r);n->x=t->x;bool dummy=false;n->r=erase(n->r,t->x.applicationID,dummy);
        } return balanceNode(n);
    }
    void show(Node*n)const{if(n){show(n->l);printApplication(n->x);show(n->r);}}
    void clear(Node*n){if(n){clear(n->l);clear(n->r);delete n;}}
public:
    AVLTree():root(NULL){} ~AVLTree(){clear(root);}
    bool insert(const Application&a){bool ok=false;root=add(root,a,ok);return ok;}
    bool search(int id)const{return find(root,id)!=NULL;}
    bool update(int id,const string&s){Node*n=find(root,id);if(!n)return false;n->x.status=s;return true;}
    bool remove(int id){bool ok=false;root=erase(root,id,ok);return ok;}
    void display()const{if(!root)cout<<"No applications.\n";else show(root);}
};

void benchmark(){
    int sizes[]={10000,25000,50000,100000};ofstream f("benchmark_avl.csv");
    f<<"Records,Insert_ms,Search_10000_ms,Update_10000_ms,Delete_10000_ms,EstimatedMemory_Bytes\n";
    for(int n:sizes){
        AVLTree d;auto t=chrono::steady_clock::now();for(int i=1;i<=n;i++)d.insert(makeApplication(i));
        auto e=chrono::steady_clock::now();double ins=chrono::duration<double,milli>(e-t).count();
        t=chrono::steady_clock::now();for(int i=1;i<=10000;i++)d.search((i*7)%n+1);
        e=chrono::steady_clock::now();double sea=chrono::duration<double,milli>(e-t).count();
        t=chrono::steady_clock::now();for(int i=1;i<=10000;i++)d.update((i*7)%n+1,"Under Review");
        e=chrono::steady_clock::now();double upd=chrono::duration<double,milli>(e-t).count();
        t=chrono::steady_clock::now();for(int i=1;i<=10000;i++)d.remove(i);
        e=chrono::steady_clock::now();double del=chrono::duration<double,milli>(e-t).count();
        long long mem=1LL*n*(sizeof(Application)+2*sizeof(void*)+sizeof(int));
        f<<n<<","<<ins<<","<<sea<<","<<upd<<","<<del<<","<<mem<<"\n";
        cout<<"Finished AVL benchmark for "<<n<<" records.\n";
    }cout<<"Saved benchmark_avl.csv\n";
}
int main(){
    AVLTree db;saveSampleCSV(50000);for(int i=1;i<=50000;i++)db.insert(makeApplication(i));int c;
    do{
        cout<<"\n=== IBCC TRACKING - DS2 AVL TREE ===\n1 Add\n2 Search\n3 Update status\n4 Delete\n5 Display all (sorted by ID)\n6 Benchmark\n7 Exit\nChoice: ";
        if(!(cin>>c)){cin.clear();cin.ignore(10000,'\n');c=0;}
        if(c==1){Application x;cout<<"ID: ";cin>>x.applicationID;cout<<"Student name: ";getline(cin>>ws,x.studentName);cout<<"Document type: ";getline(cin,x.documentType);cout<<"Status: ";getline(cin,x.status);cout<<(db.insert(x)?"Added.\n":"ID already exists.\n");}
        else if(c==2){int id;cout<<"ID: ";cin>>id;cout<<(db.search(id)?"Found.\n":"Not found.\n");}
        else if(c==3){int id;cout<<"ID: ";cin>>id;cout<<(db.update(id,getStatus())?"Updated.\n":"Not found.\n");}
        else if(c==4){int id;cout<<"ID: ";cin>>id;cout<<(db.remove(id)?"Deleted.\n":"Not found.\n");}
        else if(c==5)db.display();else if(c==6)benchmark();else if(c==7)cout<<"Goodbye.\n";else if(c!=0)cout<<"Invalid choice.\n";
    }while(c!=7);
}
