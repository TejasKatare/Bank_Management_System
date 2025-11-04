#include<bits/stdc++.h>
#include<vector>
#include<fstream>
using namespace std;
class Acc{
    private:
    string FName;
    string LName;
    int Bal;
    int AccNo;
    public:
    static int acc_no;
    void open_acc(){
        cout<<"Enter First Name: ";
        cin>>FName;
        cout<<"Enter Last Name: ";
        cin>>LName;
        cout<<"Enter initial Balance: ";
        cin>>Bal;
        AccNo=++acc_no;
        cout<<"\nCongratulation Account is Crated\n";
    }
    friend ifstream& operator>>(ifstream& file,Acc& A);
    friend int fid(vector<Acc> &Accnts);
    friend ostream& operator<<(ostream& cout,Acc &A);
    void deposite(int money){
        Bal+=money;
    }
    void withdrawal(int money){
        if(Bal>=money){
        Bal-=money;
        cout<<"\nAmount Withdrawal\n";
        }
        else
        cout<<"\nBalance is not sufficient\n";
    }
    friend ofstream& operator<<(ofstream& file,Acc& A);
};
int Acc::acc_no;
ostream& operator<<(ostream& cout,Acc &A){
    cout<<"First Name: "<<A.FName<<endl;
    cout<<"Last Name: "<<A.LName<<endl;
    cout<<"Account Number: "<<A.AccNo<<endl;
    cout<<"Balance: "<<A.Bal<<endl;
    return cout;
}
ifstream& operator>>(ifstream &file,Acc &A){
    file>>A.FName;
    file>>A.LName;
    file>>A.AccNo;
    file>>A.Bal;
    return file;
}
ofstream& operator<<(ofstream& file,Acc& A){
    file<<endl<<A.FName;
    file<<endl<<A.LName;
    file<<endl<<A.AccNo;
    file<<endl<<A.Bal;
    return file;
}
vector<Acc> start(){
    ifstream file("Bank.txt");
    if(file.is_open()==0){
        ofstream File("Bank.txt");
        File<<0;
        file.open("Bank.txt");
    }
    file>>Acc::acc_no;
    vector<Acc>Accnts;
    while(!file.eof())
    {
        Acc A;
        file>>A;
        Accnts.push_back(A);
    }
    return Accnts;
}
void close(vector<Acc> &Acnts){
    ofstream file("Bank.txt");
    file<<Acc::acc_no<<endl;
    for(int i=0;i<Acnts.size();i++){
        file<<Acnts[i];
    }
}
int fid(vector<Acc> &Accnts){
    cout<<"Enter Account Number: ";
    int accno;
    cin>>accno;
    int id;
    bool idfound=false;
    for(int a=0,b=Accnts.size()-1;a<=b;){
        int mid=a+b/2;
        if(a==b){
            if(Accnts[a].AccNo!=accno)
            break;
        }
        if(Accnts[mid].AccNo==accno){
            id=mid;
            idfound=true;
            break;
        }
        else if(Accnts[mid].AccNo>accno)
            b=mid;
        else
            a=mid;
    }
    if(idfound){
        return id;
    }
    else
        throw 101;
}
int main(int argc, char const *argv[])
{
    vector<Acc> Accounts;
    ifstream file("Bank.txt");
    Accounts=start();
    cout<<"***Banking System***\n";
    int choice;
    do
    {
        cout<<endl;
        cout<<"\tSelect one option below\n";
        cout<<"\t1.Open an Account\n";
        cout<<"\t2.Balance Enquiry\n";
        cout<<"\t3.Deposit\n";
        cout<<"\t4.Withdrawal\n";
        cout<<"\t5.Close an Account\n";
        cout<<"\t6.Show All Accounts\n";
        cout<<"\t7.Quit\n";
        cout<<"Enter your choice: ";
        cin>>choice;
        if(choice==1){
            Acc A;
            A.open_acc();
            cout<<A;
            Accounts.push_back(A);
        }
        else if(choice==2){
            try
            {
                int id=fid(Accounts);
                cout<<"\nYour Account Details\n";
                cout<<Accounts[id];
            }
            catch(int x)
            {
                if(x==101)
                cout<<"Account Number is not found\n";
            }
        }
        else if(choice==3){
            try
            {
                int id=fid(Accounts);
                cout<<"Enter Balance: ";
                int dep;
                cin>>dep;
                Accounts[id].deposite(dep);
                cout<<"\nAmount is Deposited\n";
                cout<<Accounts[id];
            }
            catch(int x)
            {
                if(x==101)
                cout<<"Account Number is not found\n";
            }
        }
        else if(choice==4){
            try
            {
                int id=fid(Accounts);
                cout<<"Enter Balance: ";
                int wdl;
                cin>>wdl;
                Accounts[id].withdrawal(wdl);
                cout<<Accounts[id];
            }
            catch(int x)
            {
                if(x==101)
                cout<<"Account Number is not found\n";
            }
        }
        else if(choice==5){
            try
            {
                int id=fid(Accounts);
                cout<<"\nAccount is closed\n";
                cout<<Accounts[id];
                Accounts.erase(Accounts.begin()+id);
            }
            catch(int x)
            {
                if(x==101)
                cout<<"Account Number is not found\n";
            }
        }
        else if(choice==6){
            if(Accounts.size()==0){
                cout<<"There are zero accounts\n";
            }
            else{
            for (int i=0;i<Accounts.size();i++)
            {
                cout<<"\nAccount "<<i+1<<endl;
                cout<<Accounts[i];
            }
            cout<<endl;
            }
        }
    } while(choice!=7);
    close(Accounts);
}
