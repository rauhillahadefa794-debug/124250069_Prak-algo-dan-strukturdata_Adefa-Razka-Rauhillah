#include <iostream>
#include <cstdio>
#include <cstring>
#include <cstdlib>
using namespace std;

struct roti{
    int id;
    char nama[50];
    int harga;
    int stok;
};

// buat invoice
char invNama[50];
int invHarga;
int invJumlah;
int invTotal;

// awalnya awal sama buat lain lainnya
void welcome(){
    cout<<"\n==================="<<endl;
    cout<<"\nWELCOME TO BAKERY FOAM\n"<<endl;
    cout<<"\n==================="<<endl;
    cout<<"1. masuk sebagai karyawan "<<endl;
    cout<<"2. masuk sebagai pembeli "<<endl;
    cout<<"3. gak jadi masuk "<<endl;
}

bool login(){
    char username[50];
    int password;

    cout<<"Masukan username : ";
    cin>>username;

    cout<<"Masukan password : ";
    cin>>password;

    if(strcmp(username,"admin")==0 && password==123){
        return true;
    }
    return false;
}

void tampilanmenu(){
    cout<<"\n==================="<<endl;
    cout<<"\nWELCOME TO BAKERY FOAM\n"<<endl;
    cout<<"\n==================="<<endl;
    cout<<"1. tambah menu roti "<<endl;
    cout<<"2. lihat menu roti  "<<endl;
    cout<<"3. edit menu roti "<<endl;
    cout<<"4. keluar "<<endl;
}

void milih(){
    char lantik;
    cout<<"lanjut atau tidak ?(L/T) : ";
    cin>>lantik;

    if(lantik=='L' || lantik=='l'){
        system("cls");
    }else{
        cout<<"Terima kasih"<<endl;
        exit(0);
    }
}


int mbacaFile(roti *r, const char *namaFile){
    FILE *file = fopen(namaFile,"r");
    if(file==NULL){
        return 0;
    }

    int i=0;
    while(fscanf(file,"%d %s %d %d",&r[i].id,r[i].nama,&r[i].harga,&r[i].stok)!=EOF){
        i++;
    }

    fclose(file);
    return i;
}

// sorting
void ascsorting(){
    roti r[100];
    int n = mbacaFile(r,"roti.txt");

    for(int i=0;i<n-1;i++){
        for(int j=0;j<n-i-1;j++){
            if(r[j].harga > r[j+1].harga){
                roti temp = r[j];
                r[j]=r[j+1];
                r[j+1]=temp;
            }
        }
    }

    for(int i=0;i<n;i++){
        cout<<r[i].id<<" "<<r[i].nama<<" "<<r[i].harga<<" "<<r[i].stok<<endl;
    }

    milih();
}

void quickSortDesc(roti *r,int low,int high){
    int i=low, j=high;
    int pivot=r[(low+high)/2].harga;

    while(i<=j){
        while(r[i].harga > pivot) i++;
        while(r[j].harga < pivot) j--;

        if(i<=j){
            roti temp=r[i];
            r[i]=r[j];
            r[j]=temp;
            i++; j--;
        }
    }

    if(low<j) quickSortDesc(r,low,j);
    if(i<high) quickSortDesc(r,i,high);
}

void descsorting(){
    roti r[100];
    int n = mbacaFile(r,"roti.txt");

    quickSortDesc(r,0,n-1);

    for(int i=0;i<n;i++){
        cout<<r[i].id<<" "<<r[i].nama<<" "<<r[i].harga<<" "<<r[i].stok<<endl;
    }

    milih();
}

// kry menu
void menu1kry(){
    int jumlah;
    cout<<"JUMLAH DATA = "; cin>>jumlah;

    roti *r = new roti[jumlah];

    FILE *file = fopen("roti.txt","a");

    for(int i=0;i<jumlah;i++){
        cout<<"Data ke-"<<i+1<<endl;
        cout<<"ID : "; cin>>r[i].id;
        cout<<"Nama : "; cin>>r[i].nama;
        cout<<"Harga : "; cin>>r[i].harga;
        cout<<"Stok : "; cin>>r[i].stok;

        fprintf(file,"%d %s %d %d\n",r[i].id,r[i].nama,r[i].harga,r[i].stok);
    }

    fclose(file);
    delete[] r;

    cout<<"Data telah tersimpan"<<endl;
    milih();
}

void menu2kry(){
    int pilih;
    cout<<"1. ASC\n2. DESC\nPilih : ";
    cin>>pilih;

    if(pilih==1) ascsorting();
    else descsorting();
}

void menu3kry(){
    roti r[100];
    int n = mbacaFile(r,"roti.txt");

    int id;
    cout<<"Masukkan ID : ";
    cin>>id;

    bool ketemu=false;

    for(int i=0;i<n;i++){
        if(r[i].id==id){
            ketemu=true;

            cout<<"Data Lama"<<endl;
            cout<<r[i].nama<<" "<<r[i].harga<<" "<<r[i].stok<<endl;

            cout<<"Data Baru"<<endl;
            cout<<"Nama : "; cin>>r[i].nama;
            cout<<"Harga : "; cin>>r[i].harga;
            cout<<"Stok : "; cin>>r[i].stok;
        }
    }

    if(!ketemu){
        cout<<"Tidak ditemukan"<<endl;
        return;
    }

    FILE *file=fopen("roti.txt","w");

    for(int i=0;i<n;i++){
        fprintf(file,"%d %s %d %d\n",r[i].id,r[i].nama,r[i].harga,r[i].stok);
    }

    fclose(file);
    cout<<"Berhasil diupdate"<<endl;
}

// plg menu
void menuawalplg(){
	cout<<"Menu Pelanggan "<<endl;
    cout<<"1. Cari roti"<<endl;
    cout<<"2. Beli roti"<<endl;
    cout<<"3. invoice roti"<<endl;
    cout<<"4. log out"<<endl;
}


void menu1plg(){
    roti r[100];
    int n = mbacaFile(r,"roti.txt");

    char cari[50];
    cout<<"Cari : "; cin>>cari;

    bool ketemu=false;

    for(int i=0;i<n;i++){
        if(strcmp(r[i].nama,cari)==0){
            cout<<r[i].id<<" "<<r[i].nama<<" "<<r[i].harga<<" "<<r[i].stok<<endl;
            ketemu=true;
        }
    }

    if(!ketemu) cout<<"Tidak ditemukan"<<endl;

    milih();
}


void menu2plg(){
    roti r[100];
    int n = mbacaFile(r,"roti.txt");

    for(int i=0;i<n;i++){
        cout<<r[i].id<<" "<<r[i].nama<<" "<<r[i].harga<<" "<<r[i].stok<<endl;
    }

    int id,jumlah;
    cout<<"ID : "; cin>>id;

    for(int i=0;i<n;i++){
        if(r[i].id==id){
            cout<<"Jumlah : "; cin>>jumlah;

            if(jumlah>r[i].stok){
                cout<<"Stok kurang"<<endl;
                return;
            }

            r[i].stok -= jumlah;

            strcpy(invNama,r[i].nama);
            invHarga=r[i].harga;
            invJumlah=jumlah;
            invTotal=jumlah*r[i].harga;
        }
    }

    FILE *file=fopen("roti.txt","w");

    for(int i=0;i<n;i++){
        fprintf(file,"%d %s %d %d\n",r[i].id,r[i].nama,r[i].harga,r[i].stok);
    }

    fclose(file);

    cout<<"Pembelian berhasil"<<endl;
    milih();
}


void menu3plg(){
	cout<<endl;
    cout<<"\n======= INVOICE ======="<<endl;
    cout<<"Nama : "<<invNama<<endl;
    cout<<"Harga : "<<invHarga<<endl;
    cout<<"Jumlah : "<<invJumlah<<endl;
    cout<<"Total : "<<invTotal<<endl;
    cout<<"======================="<<endl;

    milih();
}

// inti
int main(){
    int pilih;

    do{
        welcome();
        cout<<"Pilih : ";
        cin>>pilih;

        if(pilih==1){
            if(login()){
                int p;
                do{
                    tampilanmenu();
                    cout<<"Pilih = ";
                    cin>>p;

                    switch(p){
                        case 1: menu1kry(); system("cls"); break;
                        case 2: menu2kry(); system("cls"); break;
                        case 3: menu3kry(); system("cls"); break;
                    }
                }while(p!=4);
            }else{
                cout<<"Login gagal"<<endl;
            }
        }

        else if(pilih==2){
            int p;
            do{
                menuawalplg();
                cout<<"pilih = ";
                cin>>p;

                switch(p){
                    case 1: menu1plg(); system("cls"); break;
                    case 2: menu2plg(); system("cls"); break;
                    case 3: menu3plg(); system("cls"); break;
                }
            }while(p!=4);
        }else{
			cout<<"terima kasih sudah masuk ke program walaupun gak jadi"<<endl;
			return 0;
			}

    }while(true);
}
