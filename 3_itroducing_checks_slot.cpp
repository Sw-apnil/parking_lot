
#include<bits/stdc++.h>
using namespace std;
enum Size { SMALL, MEDIUM, LARGE };
class vehicle{
    public:
        string number;
        Size size;
        bool isElectric;
        vehicle(string num,Size sze,bool electric){
            number=num;
            this->size=sze;
            isElectric=electric;
        }

};

class Slot{
    private:
        int number;
        bool isoccupied;
        bool isEvsupported;
        Size size;
        vehicle* parkedvehicle;
        public:
        Slot(int num,Size s,bool evsupported=false){
            number=num;
            isoccupied=false;
            parkedvehicle=nullptr;
            isEvsupported=evsupported;
            size=s;
        }
        bool park(vehicle* veh){
            if(isoccupied){
                cout<<"Slot "<<number<<" is already occupied by car with number "<<parkedvehicle->number<<endl;
                return false;
            }
            if(!canfit(veh)){
                cout<<"Car with number "<<veh->number<<" cannot fit in slot "<<number<<endl;
                return false;
            }
            parkedvehicle=veh;
            isoccupied=true;
            cout<<"Car with number "<<veh->number<<" parked at spot "<<number<<endl;
            return true;
        }
        bool hasvehicle(const string &num) const{
            return isoccupied && parkedvehicle->number==num;
        }
        int getnumber(){
            int num=this->number;
            return num;
        }
        void remove(){
            if(!isoccupied){
                cout<<"Slot "<<number<<" is already empty"<<endl;
                return;
            }
            cout<<"Car with number "<<parkedvehicle->number<<" unparked from spot "<<number<<endl;
            parkedvehicle=nullptr;
            isoccupied=false;
        }
        bool isfree(){
            return !isoccupied;
        }
        bool canfit(vehicle* veh){
            if(isfree()&& size>=veh->size && (!veh->isElectric || isEvsupported)){
                return true;
            }
            return false;
        }


};
class ParkingStrategy{
    
    public:
    virtual Slot* findSlot(vector<Slot>& slots,vehicle* veh)=0;
    virtual ~ParkingStrategy() {}
};
class FirstFitStrategy:public ParkingStrategy{
    public:
    Slot* findSlot(vector<Slot>& slots,vehicle* veh){
        for(auto &slot:slots){
            if(slot.canfit(veh)){
                return &slot;
            }
        }
        return nullptr;
    }
};
class ParkingLot{
    vector<Slot>slots;
    ParkingStrategy& strategy;
    unordered_map<string, Slot*> vehicleMap;
    public:
    //add the slots to the parking lot
    ParkingLot(int n, ParkingStrategy& strat) : strategy(strat) {
        for(int i=1;i<=n;i++){
            bool evsupported = (i%2==0);
            Size size = static_cast<Size>((i%3));
            slots.push_back(Slot(i,size,evsupported));
        }
    }
    void parkveh(vehicle* veh){
       
        string num=veh->number;
        if(vehicleMap.find(num)!=vehicleMap.end()){
            cout<<"Car with number "<<num<<" is already parked at spot "<<vehicleMap[num]->getnumber()<<endl;
            return;
        }
        Slot* slot=strategy.findSlot(slots,veh);
        if(slot){
            bool flag=slot->park(veh);
            if(flag)vehicleMap[num] = slot;
        }
        else{
            cout<<"No available parking spot for car with number "<<veh->number<<endl;
        }
    }
    void unparkveh(string number){
        if(vehicleMap.find(number)==vehicleMap.end()){
            cout<<"Car with number "<<number<<" not found in any parking spot"<<endl;
            return;
        }
        Slot* slot=vehicleMap[number];
        slot->remove();
        vehicleMap.erase(number);
    }

};

int main() {

    // Step 1: Create strategy
    FirstFitStrategy strategy;

    // Step 2: Create parking lot with 6 slots
    ParkingLot lot(6, strategy);

    // Step 3: Create vehicles
    vehicle v1("KA01", SMALL, false);
    vehicle v2("KA02", MEDIUM, false);
    vehicle v3("KA03", LARGE, true);   // EV vehicle
    vehicle v4("KA04", SMALL, true);   // small EV
    vehicle v5("KA05", LARGE, false);

    cout << "\n--- Parking Vehicles ---\n";

    lot.parkveh(&v1);
    lot.parkveh(&v2);
    lot.parkveh(&v3);
    lot.parkveh(&v4);
    lot.parkveh(&v5);

    cout << "\n--- Duplicate Parking Test ---\n";
    lot.parkveh(&v1);  // should fail

    cout << "\n--- Unparking Vehicle ---\n";
    lot.unparkveh("KA02");

    cout << "\n--- Unparking Non-existing Vehicle ---\n";
    lot.unparkveh("KA99");  // should fail

    cout << "\n--- Parking After Freeing Slot ---\n";
    vehicle v6("KA06", MEDIUM, false);
    lot.parkveh(&v6);

    cout << "\n--- EV Constraint Test ---\n";
    vehicle v7("KA07", LARGE, true);
    lot.parkveh(&v7);  // should only go to EV-supported slot

    return 0;
}