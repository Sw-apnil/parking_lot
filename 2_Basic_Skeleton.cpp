
#include<bits/stdc++.h>
using namespace std;
class vehicle{
    public:
        string number;
        vehicle(string num){
            number=num;
        }

};

class Slot{
    private:
        int number;
        bool isoccupied;
        vehicle* parkedvehicle;
        public:
        Slot(int num){
            number=num;
            isoccupied=false;
            parkedvehicle=nullptr;
        }
        void park(vehicle* veh){
            if(isoccupied){
                cout<<"Slot "<<number<<" is already occupied by car with number "<<parkedvehicle->number<<endl;
                return;
            }
            parkedvehicle=veh;
            isoccupied=true;
            cout<<"Car with number "<<veh->number<<" parked at spot "<<number<<endl;
        }
        bool hasvehicle(string num){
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


};

class ParkingLot{
    vector<Slot>slots;
    public:
    //add the slots to the parking lot
    ParkingLot(int n){
        for(int i=1;i<=n;i++){
            slots.push_back(Slot(i));
        }
    }
    void parkveh(vehicle* veh){
        for(auto &slot:slots){ 
            if(slot.hasvehicle(veh->number)){
                cout<<"Car with number "<<veh->number<<" is already parked at spot "<<slot.getnumber()<<endl;
                return;
            }  
        }
        for(auto &slot:slots){ 
            if(slot.isfree()){
                slot.park(veh);
                return;
            }
        }
        cout<<"No available parking spot for car with number "<<veh->number<<endl;
    }
    void unparkveh(string number){
        for(auto &slot:slots){
            if(!slot.isfree() && slot.hasvehicle(number)){
                slot.remove();
                return;
            }
        }
    }

};