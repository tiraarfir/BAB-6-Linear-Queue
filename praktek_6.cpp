#include <iostream>
using namespace std;
#define MAX 5
class Queue
{
private:
    int front,rear;
    int ele[MAX];
public:
    Queue() //Inisialisasi queue
    {
        front = 0;
        rear = -1;
    }
    int isFull();
    int isEmpty();
    void insertQueue(int item);
    int deleteQueue(int *item);
};

// Untuk mengecek antrian sudah penuh atau belum
int Queue::isFull()
{
    int full = 0 ;
    if( rear == MAX-1 )
        full = 1;
    return full;
}

// Untuk memeriksa antrian kosong atau tidak (LOGIKA ASLI DIPERTAHANKAN)
int Queue::isEmpty()
{
    int empty = 0 ;
    if( front == rear + 1 )
        empty = 1;
    return empty;
}

// Masukkan Item ke queue
void Queue:: insertQueue(int item)
{
    if( isFull() )
    {
        cout<<"\nQueue OverFlow" << endl;
        return;
    } 
    ele[++rear]=item;
    cout<<"\nNilai yang disisipkan :" << item;
}

// Hapus item dari queue (LOGIKA PERBAIKAN)
int Queue:: deleteQueue(int *item)
{
    if( isEmpty() )
    {
        cout<<"\nQueue Underflow" << endl;
        return -1;
    }

    *item = ele[front]; // Ambil nilai
    
    // ******* PERBAIKAN: Cek apakah ini adalah elemen terakhir *******
    if (front == rear) {
        // Jika iya, reset antrian ke kondisi kosong awal
        front = 0;
        rear = -1;
    } else {
        // Jika bukan, geser front ke elemen berikutnya
        front++;
    }
    
    return 0;
}

int main()
{
    int item=0;
    Queue q = Queue();
    
    // Pengisian 6x (ke-6 gagal)
    q.insertQueue(10); // Insert
    q.insertQueue(20); // Insert
    q.insertQueue(30); // Insert
    q.insertQueue(40); // Insert
    q.insertQueue(50); // Insert
    q.insertQueue(60); // GAGAL: Queue OverFlow
    
    // Penghapusan 6x
    if(q.deleteQueue( &item)==0) 
        cout<<"\nItem dihapus : "<< item; // 10
    if(q.deleteQueue( &item)==0) 
        cout<<"\nItem dihapus : "<< item; // 20
    if(q.deleteQueue( &item)==0) 
        cout<<"\nItem dihapus : "<< item; // 30
    if(q.deleteQueue( &item)==0) 
        cout<<"\nItem dihapus : "<< item; // 40
    if(q.deleteQueue( &item)==0) 
        cout<<"\nItem dihapus : "<< item; // 50 (RESET Terjadi di sini)
    if(q.deleteQueue( &item)==0) 
        cout<<"\nItem dihapus : "<< item; // GAGAL: Queue Underflow
    
    // UJI COBA INSERT SETELAH RESET (HANYA MUNGKIN JIKA KODE DIPERBAIKI)
    cout << "\n\n--- Uji Coba Insert Setelah Reset ---" << endl;
    q.insertQueue(70); // BERHASIL: Karena antrian sudah direset
    q.insertQueue(80); // BERHASIL
    
    cout<< endl;
    return 0;
}
