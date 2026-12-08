#include<iostream>
#include<string>
#include<iomanip>
#include<limits>
#include<cstdlib>
#include<climits>
using namespace std;

// Khung gio (tinh theo gio vao). De bai khong quy dinh, sua tai day neu giang vien cho khung khac.
const int CAO_DIEM_SANG_TU = 7,  CAO_DIEM_SANG_DEN = 9;   // 7h - truoc 9h
const int CAO_DIEM_CHIEU_TU = 17, CAO_DIEM_CHIEU_DEN = 19; // 17h - truoc 19h
const int THAP_DIEM_TU = 22,     THAP_DIEM_DEN = 5;        // 22h - truoc 5h

class Vehicle{
protected:
    int vehicleID;
    int entryTime;
    int parkingDuration;

    // Cong thuc chung: lop con chi can truyen don gia
    double tinhTheoDonGia(double donGia) const{
        bool caoDiem = (entryTime >= CAO_DIEM_SANG_TU && entryTime < CAO_DIEM_SANG_DEN)
                    || (entryTime >= CAO_DIEM_CHIEU_TU && entryTime < CAO_DIEM_CHIEU_DEN);
        bool thapDiem = entryTime >= THAP_DIEM_TU || entryTime < THAP_DIEM_DEN;

        int gioDau = parkingDuration < 2 ? parkingDuration : 2;
        int gioSau = parkingDuration - gioDau;

        if(caoDiem) return donGia * (gioDau * 1.30 + gioSau);
        if(thapDiem) return donGia * (gioDau * 0.95 + gioSau * 0.90);
        return donGia * parkingDuration;
    }

    void hienThiChung() const{
        cout << "\nMa xe: " << vehicleID;
        cout << "\nLoai xe: " << getType();
        cout << "\nGio vao: " << entryTime;
        cout << "\nThoi gian do: " << parkingDuration;
        cout << "\nPhi: $" << fixed << setprecision(2) << calculateFee();
    }

public:
    Vehicle(int id, int entry, int duration)
        : vehicleID(id), entryTime(entry), parkingDuration(duration) {}

    virtual ~Vehicle() {}

    int getID() const{ return vehicleID; }
    int getEntryTime() const{ return entryTime; }
    int getParkingDuration() const{ return parkingDuration; }

    void setID(int id){ vehicleID = id; }
    void setEntryTime(int gio){ entryTime = gio; }
    void setParkingDuration(int tg){ parkingDuration = tg; }

    virtual double calculateFee() const = 0;
    virtual void display() const = 0;
    virtual string getType() const = 0;

    // Can cho viec sao chep sau (deep copy) ParkingLot
    virtual Vehicle* clone() const = 0;
};

class Car final : public Vehicle{
private:
    int numberOfSeats;

public:
    Car(int id, int entry, int duration, int seats)
        : Vehicle(id, entry, duration), numberOfSeats(seats) {}

    double calculateFee() const override{ return tinhTheoDonGia(6.0); }

    void display() const override{
        hienThiChung();
        cout << "\nSo cho ngoi: " << numberOfSeats << endl;
    }

    string getType() const override{ return "Car"; }
    Vehicle* clone() const override{ return new Car(*this); }
};

class Motorcycle final : public Vehicle{
private:
    int engineCapacity;

public:
    Motorcycle(int id, int entry, int duration, int cc)
        : Vehicle(id, entry, duration), engineCapacity(cc) {}

    double calculateFee() const override{ return tinhTheoDonGia(4.0); }

    void display() const override{
        hienThiChung();
        cout << "\nDung tich: " << engineCapacity << " cc" << endl;
    }

    string getType() const override{ return "Motorcycle"; }
    Vehicle* clone() const override{ return new Motorcycle(*this); }
};

class Bicycle final : public Vehicle{
private:
    bool isElectric;

public:
    Bicycle(int id, int entry, int duration, bool electric)
        : Vehicle(id, entry, duration), isElectric(electric) {}

    double calculateFee() const override{ return tinhTheoDonGia(2.0); }

    void display() const override{
        hienThiChung();
        cout << "\nKieu xe dap: " << (isElectric ? "Xe dap dien" : "Xe dap thuong") << endl;
    }

    string getType() const override{ return "Bicycle"; }
    Vehicle* clone() const override{ return new Bicycle(*this); }
};

class ParkingLot{
private:
    int parkID;
    char size;
    int capacity;
    int currentVehicleCount;
    Vehicle** vehicles;

public:
    ParkingLot(){
        parkID = 0;
        size = 'S';
        capacity = 1;
        currentVehicleCount = 0;

        vehicles = new Vehicle*[capacity];

        for(int i = 0; i < capacity; i++){
            vehicles[i] = nullptr;
        }
    }

    ParkingLot(int id, char s){
        parkID = id;
        size = s;
        currentVehicleCount = 0;

        if(size == 'S') capacity = 1;
        else if(size == 'M') capacity = 2;
        else if(size == 'L') capacity = 3;
        else capacity = 1;

        vehicles = new Vehicle*[capacity];

        for(int i = 0; i < capacity; i++){
            vehicles[i] = nullptr;
        }
    }

    ~ParkingLot(){
        for(int i = 0; i < currentVehicleCount; i++){
            delete vehicles[i];
        }

        delete[] vehicles;
    }

    ParkingLot(const ParkingLot& other){
        parkID = other.parkID;
        size = other.size;
        capacity = other.capacity;
        currentVehicleCount = other.currentVehicleCount;

        vehicles = new Vehicle*[capacity];

        for(int i = 0; i < capacity; i++){
            vehicles[i] = nullptr;
        }

        for(int i = 0; i < currentVehicleCount; i++){
            vehicles[i] = other.vehicles[i]->clone();
        }
    }

    ParkingLot& operator=(const ParkingLot& other){
        if(this == &other) return *this;

        for(int i = 0; i < currentVehicleCount; i++){
            delete vehicles[i];
        }

        delete[] vehicles;

        parkID = other.parkID;
        size = other.size;
        capacity = other.capacity;
        currentVehicleCount = other.currentVehicleCount;

        vehicles = new Vehicle*[capacity];

        for(int i = 0; i < capacity; i++){
            vehicles[i] = nullptr;
        }

        for(int i = 0; i < currentVehicleCount; i++){
            vehicles[i] = other.vehicles[i]->clone();
        }

        return *this;
    }

    int getID() const{
        return parkID;
    }

    int getCount() const{
        return currentVehicleCount;
    }

    bool chua(int ma) const{
        for(int i = 0; i < currentVehicleCount; i++){
            if(vehicles[i]->getID() == ma)
                return false;
        }
        return true;
    }

    void resize(int newCapacity){
        Vehicle** newVehicles = new Vehicle*[newCapacity];

        for(int i = 0; i < newCapacity; i++){
            newVehicles[i] = nullptr;
        }

        for(int i = 0; i < currentVehicleCount; i++){
            newVehicles[i] = vehicles[i];
        }

        delete[] vehicles;

        vehicles = newVehicles;
        capacity = newCapacity;
    }

    // Thanh cong thi bai xe so huu con tro v va se tu delete
    bool addVehicle(Vehicle* v){
        if(!chua(v->getID())) return false;

        if(currentVehicleCount >= capacity){
            resize(capacity * 2);
        }

        vehicles[currentVehicleCount] = v;
        currentVehicleCount++;

        return true;
    }

    bool removeVehicle(int id){
        for(int i = 0; i < currentVehicleCount; i++){
            if(vehicles[i]->getID() == id){

                delete vehicles[i];

                for(int j = i; j < currentVehicleCount - 1; j++){
                    vehicles[j] = vehicles[j + 1];
                }

                currentVehicleCount--;

                vehicles[currentVehicleCount] = nullptr;

                return true;
            }
        }

        return false;
    }

    void displayLotInfo() const{
        cout << "\nMa bai xe: " << parkID;
        cout << "\nKich thuoc: " << size;
        cout << "\nSuc chua hien tai: " << capacity;
        cout << "\nSo xe hien co: " << currentVehicleCount << endl;

        for(int i = 0; i < currentVehicleCount; i++){
            vehicles[i]->display();
        }
    }

    // In cac xe thuoc loai can tim, tra ve so xe tim duoc
    int lietKeTheoLoai(const string& loai) const{
        int dem = 0;

        for(int i = 0; i < currentVehicleCount; i++){
            if(vehicles[i]->getType() == loai){
                cout << "\n[Bai " << parkID << "]";
                vehicles[i]->display();
                dem++;
            }
        }

        return dem;
    }

    // Cong don so xe va tong phi cua mot loai
    void congPhi(const string& loai, int& dem, double& tong) const{
        for(int i = 0; i < currentVehicleCount; i++){
            if(vehicles[i]->getType() == loai){
                dem++;
                tong += vehicles[i]->calculateFee();
            }
        }
    }
};

class SystemInterface{
private:
    int lotCapacity;
    int currentLotCount;
    ParkingLot** parkingLots;

    // Nhap so nguyen trong [min, max], nhap sai thi nhap lai
    int nhapSo(const string& loiNhac, int min, int max) const{
        int x;

        while(true){
            cout << loiNhac;

            if(cin >> x && x >= min && x <= max) return x;
            if(cin.eof()) exit(0);

            cout << "Gia tri khong hop le!\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    ParkingLot* timBai(int ma) const{
        for(int i = 0; i < currentLotCount; i++){
            if(parkingLots[i]->getID() == ma) return parkingLots[i];
        }
        return nullptr;
    }

    string chonLoai() const{
        int chon = nhapSo("Chon loai xe (1. Car, 2. Motorcycle, 3. Bicycle): ", 1, 3);

        if(chon == 1) return "Car";
        if(chon == 2) return "Motorcycle";
        return "Bicycle";
    }

public:
    SystemInterface(){
        lotCapacity = 5;
        currentLotCount = 0;

        parkingLots = new ParkingLot*[lotCapacity];

        for(int i = 0; i < lotCapacity; i++){
            parkingLots[i] = nullptr;
        }
    }

    ~SystemInterface(){
        for(int i = 0; i < currentLotCount; i++){
            delete parkingLots[i];
        }

        delete[] parkingLots;
    }

    SystemInterface(const SystemInterface& other){
        lotCapacity = other.lotCapacity;
        currentLotCount = other.currentLotCount;

        parkingLots = new ParkingLot*[lotCapacity];

        for(int i = 0; i < lotCapacity; i++){
            parkingLots[i] = nullptr;
        }

        for(int i = 0; i < currentLotCount; i++){
            parkingLots[i] = new ParkingLot(*other.parkingLots[i]);
        }
    }

    SystemInterface& operator=(const SystemInterface& other){
        if(this == &other) return *this;

        for(int i = 0; i < currentLotCount; i++){
            delete parkingLots[i];
        }

        delete[] parkingLots;

        lotCapacity = other.lotCapacity;
        currentLotCount = other.currentLotCount;

        parkingLots = new ParkingLot*[lotCapacity];

        for(int i = 0; i < lotCapacity; i++){
            parkingLots[i] = nullptr;
        }

        for(int i = 0; i < currentLotCount; i++){
            parkingLots[i] = new ParkingLot(*other.parkingLots[i]);
        }

        return *this;
    }

    void resizeSystem(int newCapacity){
        ParkingLot** newLots = new ParkingLot*[newCapacity];

        for(int i = 0; i < newCapacity; i++){
            newLots[i] = nullptr;
        }

        for(int i = 0; i < currentLotCount; i++){
            newLots[i] = parkingLots[i];
        }

        delete[] parkingLots;

        parkingLots = newLots;
        lotCapacity = newCapacity;
    }

    void taoBai(){
        int ma;
        char kt;

        ma = nhapSo("Nhap ma bai xe: ", INT_MIN, INT_MAX);

        for(int i = 0; i < currentLotCount; i++){
            if(parkingLots[i]->getID() == ma){
                cout << "Ma bai xe da ton tai!\n";
                return;
            }
        }

        if(currentLotCount >= lotCapacity){
            resizeSystem(lotCapacity * 2);
        }

        cout << "Nhap kich thuoc (S/M/L): ";
        cin >> kt;

        if(kt != 'S' && kt != 'M' && kt != 'L'){
            cout << "Kich thuoc khong hop le!\n";
            return;
        }

        parkingLots[currentLotCount] = new ParkingLot(ma, kt);
        currentLotCount++;

        cout << "Tao bai xe thanh cong!\n";
    }

    void themXe(){
        ParkingLot* bai = timBai(nhapSo("Nhap ma bai xe: ", INT_MIN, INT_MAX));

        if(bai == nullptr){
            cout << "Khong tim thay bai xe!\n";
            return;
        }

        int ma_xe = nhapSo("Nhap ma xe: ", INT_MIN, INT_MAX);

        for(int i = 0; i < currentLotCount; i++){
            if(!parkingLots[i]->chua(ma_xe)){
                cout << "Xe da ton tai!\n";
                return;
            }
        }

        int loai = nhapSo("Chon loai xe (1. Car, 2. Motorcycle, 3. Bicycle): ", 1, 3);
        int gio = nhapSo("Nhap gio vao (0-23): ", 0, 23);
        int tg = nhapSo("Nhap so gio do (1-23): ", 1, 23);

        Vehicle* newVehicle = nullptr;

        // Chi re nhanh khi khoi tao doi tuong
        if(loai == 1){
            int seats = nhapSo("Nhap so cho ngoi: ", 1, 100);
            newVehicle = new Car(ma_xe, gio, tg, seats);
        }
        else if(loai == 2){
            int cc = nhapSo("Nhap dung tich (cc): ", 1, 3000);
            newVehicle = new Motorcycle(ma_xe, gio, tg, cc);
        }
        else{
            int dien = nhapSo("Xe dap dien? (1. Co, 0. Khong): ", 0, 1);
            newVehicle = new Bicycle(ma_xe, gio, tg, dien == 1);
        }

        if(bai->addVehicle(newVehicle)){
            cout << "Them xe thanh cong!\n";
        }
        else{
            delete newVehicle;
            cout << "Xe da ton tai!\n";
        }
    }

    void xoaBai(){
        int ma;

        ma = nhapSo("Nhap ma bai xe can xoa: ", INT_MIN, INT_MAX);

        for(int i = 0; i < currentLotCount; i++){
            if(parkingLots[i]->getID() == ma){

                delete parkingLots[i];

                for(int j = i; j < currentLotCount - 1; j++){
                    parkingLots[j] = parkingLots[j + 1];
                }

                currentLotCount--;

                parkingLots[currentLotCount] = nullptr;

                cout << "Xoa bai xe thanh cong!\n";
                return;
            }
        }

        cout << "Khong tim thay bai xe!\n";
    }

    void layXe(){
        int ma_bai, ma_xe;

        ma_bai = nhapSo("Nhap ma bai xe: ", INT_MIN, INT_MAX);

        ma_xe = nhapSo("Nhap ma xe can lay: ", INT_MIN, INT_MAX);

        for(int i = 0; i < currentLotCount; i++){
            if(parkingLots[i]->getID() == ma_bai){

                if(parkingLots[i]->removeVehicle(ma_xe)){
                    cout << "Lay xe thanh cong!\n";
                }
                else{
                    cout << "Khong tim thay xe!\n";
                }

                return;
            }
        }

        cout << "Khong tim thay bai xe!\n";
    }

    void hienThi(){
        if(currentLotCount == 0){
            cout << "Chua co bai xe nao!\n";
            return;
        }

        for(int i = 0; i < currentLotCount; i++){
            parkingLots[i]->displayLotInfo();
        }
    }

    void hienThiMotBai(){
        ParkingLot* bai = timBai(nhapSo("Nhap ma bai xe: ", INT_MIN, INT_MAX));

        if(bai == nullptr){
            cout << "Khong tim thay bai xe!\n";
            return;
        }

        bai->displayLotInfo();
    }

    void lietKeXe(){
        string loai = chonLoai();
        int dem = 0;

        for(int i = 0; i < currentLotCount; i++){
            dem += parkingLots[i]->lietKeTheoLoai(loai);
        }

        if(dem == 0){
            cout << "Khong co xe thuoc loai nay!\n";
        }
    }

    void phiTrungBinh(){
        const string cacLoai[] = {"Car", "Motorcycle", "Bicycle"};

        cout << "\nPHI DO XE TRUNG BINH\n";

        for(const string& loai : cacLoai){
            int dem = 0;
            double tong = 0;

            for(int i = 0; i < currentLotCount; i++){
                parkingLots[i]->congPhi(loai, dem, tong);
            }

            cout << loai << ": ";

            if(dem == 0) cout << "chua co xe\n";
            else cout << dem << " xe, trung binh = $"
                      << fixed << setprecision(2) << tong / dem << endl;
        }
    }

    void runMenu(){
        int chon;

        do{
            cout << "\n===== QUAN LY BAI XE =====\n";
            cout << "1. Tao bai xe\n";
            cout << "2. Them phuong tien\n";
            cout << "3. Xoa bai xe\n";
            cout << "4. Lay xe ra\n";
            cout << "5. Hien thi danh sach bai xe\n";
            cout << "6. Hien thi xe theo bai cu the\n";
            cout << "7. Liet ke xe theo loai\n";
            cout << "8. Phi do xe trung binh theo loai\n";
            cout << "9. Thoat\n";

            chon = nhapSo("Nhap lua chon: ", 1, 9);

            switch(chon){
                case 1: taoBai(); break;
                case 2: themXe(); break;
                case 3: xoaBai(); break;
                case 4: layXe(); break;
                case 5: hienThi(); break;
                case 6: hienThiMotBai(); break;
                case 7: lietKeXe(); break;
                case 8: phiTrungBinh(); break;
                case 9: cout << "Ket thuc chuong trinh!\n"; break;
            }

        }while(chon != 9);
    }
};

int main(){
    SystemInterface ql;
    ql.runMenu();

    return 0;
}
