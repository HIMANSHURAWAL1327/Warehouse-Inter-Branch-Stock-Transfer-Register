#include <iostream>
#include <cstring>
using namespace std;
const int MAX_ITEMS = 10;
const int Transfer_Limit = 100;
const int MAX_LOG = 50;

struct Item {
    int  code;
    char name[30];
    int  qty;
   };
 
   class StockException {
public:
    char message[100];
    StockException(const char* msg) {
        strcpy(message,msg);
    }
};
 
class TransferStats{
    static int success;
    static int failed;
    static int qty;
public:
    static void addSuccess(int q) {
        success++;
        qty += q;
    }
    static void addFailed() {
        failed++;
    }
    static void print() {
        cout << "\n--- Transfer Statistics ---\n";
        cout << "Successful : " << success << endl;
        cout << "Failed     : " << failed << endl;
        cout << "Units moved: " << qty << endl;
    }
};
int TransferStats::success = 0;
int TransferStats::failed  = 0;
int TransferStats::qty     = 0;

class TransferRecord {
public:
    char from[30];
    char to[30];
    int code;
    int qty;
    bool ok;
    char reason[100];
    TransferRecord() {
        from[0]=0;
        to[0]=0;
        reason[0]=0;
        code=0;
        qty=0;
        ok=false;
    }
    TransferRecord(const char* f,const char* t,int c,int q,bool success,const char* r) {
        strcpy(from,f);
        strcpy(to,t);
        code=c;
        qty=q;
        ok=success;
        strcpy(reason,r);
    }
    void print() const {
        cout << from << " -> " << to << "  item " << code << "  qty " << qty
             << "  " << (ok ? "SUCCESS" : "FAILED") << "  (" << reason << ")\n";
    }
};
TransferRecord logs[MAX_LOG];
int logCount = 0;

void addLog(const char* f,const char* t,int c,int q,bool ok,const char* r) {
    if (logCount >= MAX_LOG) return;
    logs[logCount] = TransferRecord(f,t,c,q,ok,r);
    logCount++;
}
void showLog() {
    cout << "\n--- Transfer Log ---\n";
    if (logCount == 0) cout << "(no transfers yet)\n";
    for (int i = 0; i < logCount; i++) {
        cout << i+1 << ". ";
        logs[i].print();
    }
}

class BranchB;  
class BranchA {
    char branchName[30];
    Item items[MAX_ITEMS];
    int itemcount;
public:
    BranchA(const char* n) : itemcount(0) {
        strcpy(branchName,n);
    }
    const char* getName() const { return branchName; }
    void addItem(int code,const char* name,int qty) {
        if (itemcount >= MAX_ITEMS) return;
        items[itemcount].code = code;
        strcpy(items[itemcount].name, name);
        items[itemcount].qty = qty;
        itemcount++;
    }
    void display() const {
        cout << "\nStock at " << branchName << "\n";
        for (int i = 0; i < itemcount; i++)
            cout << items[i].code << "  " << items[i].name
                 << "  " << items[i].qty << "\n";
                 
    }
    friend void transferstock(BranchA& from,BranchB& to,int code,int qty);
    friend void transferstock(BranchB& from, BranchA& to,int code,int qty);
};
class BranchB {
    char branchName[30];
    Item items[MAX_ITEMS];
    int itemcount;
    public:
    BranchB(const char* name)  {
        strcpy(branchName,name);
        itemcount = 0;
    }
    const char* getName() const { return branchName; }
    void addItem(int code,const char* name,int qty){
        if (itemcount>=MAX_ITEMS) return;
        items[itemcount].code=code;
        strcpy(items[itemcount].name,name);
        items[itemcount].qty=qty;
        itemcount++;
    }
    void display() const {
        cout << "\nStock at " << branchName << "\n";
        for (int i = 0; i < itemcount; i++)
            cout << items[i].code << "  " << items[i].name
                 << "  " << items[i].qty << "\n";
    }
    friend void transferstock(BranchA& from,BranchB& to,int code,int qty);
    friend void transferstock(BranchB& from, BranchA& to,int code,int qty);
};
 
void transferstock(BranchA& from,BranchB& to,int code,int qty) {
    if(qty<=0) {
        throw StockException("Quantity must be greater than zero");
    }
    if(qty>Transfer_Limit) {
        throw StockException("Transfer limit exceeded (max 100 per transfer)");
    }
    int s=-1;
    for(int i=0;i<from.itemcount;i++){
        if(from.items[i].code==code){
            s=i;
            break;
        }
    }
    if(s==-1) {
        throw StockException("Item code not found in source branch");
    }
    if(from.items[s].qty<qty) {
        throw StockException("Not enough stock in source branch");
    }
    int d=-1;
    for(int i=0;i<to.itemcount;i++){
        if(to.items[i].code==code){
            d=i;
            break;
        }
    } 
    if(d==-1) {
     if(to.itemcount>=MAX_ITEMS) {
        throw StockException("Destination branch is full");
     }
     to.items[to.itemcount].code=code;
     strcpy(to.items[to.itemcount].name,from.items[s].name);
     to.items[to.itemcount].qty=0;
     d=to.itemcount;
        to.itemcount++;
    }
    from.items[s].qty-=qty;
    to.items[d].qty+=qty;
    cout<<"Stock transferred successfully\n";
    TransferStats::addSuccess(qty);
}
void transferstock(BranchB& from, BranchA& to,int code, int qty) {
    if(qty<=0) {
        throw StockException("Quantity must be greater than zero");
    }
    if(qty>Transfer_Limit) {
        throw StockException("Transfer limit exceeded (max 100 per transfer)");
    }
    int s=-1;
    for(int i=0;i<from.itemcount;i++){
        if(from.items[i].code==code){
            s=i;
            break;
        }
    }
    if(s==-1) {  
         throw StockException("Item code not found in source branch");
    }
    if(from.items[s].qty<qty) {
        throw StockException("Not enough stock in source branch");
    }
    int d=-1;
    for(int i=0;i<to.itemcount;i++){
        if(to.items[i].code==code){
            d=i;
            break;
        }
    } 
    if(d==-1) {
     if(to.itemcount>=MAX_ITEMS) {
        throw StockException("Destination branch is full");
     }
     to.items[to.itemcount].code=code;
     strcpy(to.items[to.itemcount].name,from.items[s].name);
     to.items[to.itemcount].qty=0;
     d=to.itemcount;
        to.itemcount++;
    }
    from.items[s].qty-=qty;
    to.items[d].qty+=qty;
    cout<<"Stock transferred successfully\n";
    TransferStats::addSuccess(qty);
}

void runTransfer(BranchA& from,BranchB& to,int code,int qty) {
    try {
        transferstock(from,to,code,qty);
        addLog(from.getName(),to.getName(),code,qty,true,"Transfer completed");
    } catch (const StockException& e) {
        cout << "Error: " << e.message << endl;
        TransferStats::addFailed();
        addLog(from.getName(),to.getName(),code,qty,false,e.message);
    }
}
void runTransfer(BranchB& from,BranchA& to,int code,int qty) {
    try {
        transferstock(from,to,code,qty);
        addLog(from.getName(),to.getName(),code,qty,true,"Transfer completed");
    } catch (const StockException& e) {
        cout << "Error: " << e.message << endl;
        TransferStats::addFailed();
        addLog(from.getName(),to.getName(),code,qty,false,e.message);
    }
}

bool readInt(const char* text,int& value) {
    cout << text;
    if (!(cin >> value)) {
        cin.clear();
        cin.ignore(1000,'\n');
        cout << "Please enter numbers only.\n";
        return false;
    }
    return true;
}
 
 int main() {
     BranchA jaipur("Jaipur");
    BranchB Jodhpur("Jodhpur");
    jaipur.addItem(101, "Steel Rods", 500);
    jaipur.addItem(102, "Cement Bags", 300);
    jaipur.addItem(103, "Paint Buckets", 80);
    Jodhpur.addItem(101, "Steel Rods", 120);
    Jodhpur.addItem(104, "Floor Tiles", 400);

    int choice=-1;
    int code,qty;
    do {
        cout << "\n===== WAREHOUSE STOCK TRANSFER REGISTER =====\n";
        cout << "1. Show stock of Jaipur\n";
        cout << "2. Show stock of Jodhpur\n";
        cout << "3. Transfer Jaipur -> Jodhpur\n";
        cout << "4. Transfer Jodhpur -> Jaipur\n";
        cout << "5. Show transfer log\n";
        cout << "6. Show statistics\n";
        cout << "0. Exit\n";
        if (!readInt("Enter choice: ",choice)) { choice=-1; continue; }

        switch (choice) {
            case 1: jaipur.display(); break;
            case 2: Jodhpur.display(); break;
            case 3:
                if (readInt("Item code: ",code) && readInt("Quantity : ",qty))
                    runTransfer(jaipur,Jodhpur,code,qty);
                break;
            case 4:
                if (readInt("Item code: ",code) && readInt("Quantity : ",qty))
                    runTransfer(Jodhpur,jaipur,code,qty);
                break;
            case 5: showLog(); break;
            case 6: TransferStats::print(); break;
            case 0: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice, try again.\n";
        }
    } while (choice != 0);
    return 0;
}