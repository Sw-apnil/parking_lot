#include<bits/stdc++.h>
#include <unistd.h>
using namespace std;
enum Size { SMALL, MEDIUM, LARGE };

class TicketIDGenerator {
private:
    static int counter;
public:
    static string generateID() {
        return "TICKET_" + to_string(++counter);
    }
};
int TicketIDGenerator::counter = 0;

class vehicle{
    public:
        string number;
        Size size;
        bool isElectric;
        bool isVIP;  // for VIP strategy
        vehicle(string num,Size sze,bool electric,bool vip=false){
            number=num;
            size=sze;
            isElectric=electric;
            isVIP=vip;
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
        bool canfit(vehicle* veh){
            if(!isoccupied && size>=veh->size && (!veh->isElectric || isEvsupported)){
                return true;
            }
            return false;
        }
        bool park(vehicle* veh){
            if(isoccupied){
                cout << "Slot " << number << " is already occupied by car with number "
                    << parkedvehicle->number << endl;
                return false;
            }

            if(size < veh->size || (veh->isElectric && !isEvsupported)){
                cout << "Car with number " << veh->number << " cannot fit in slot " << number << endl;
                return false;
            }

            parkedvehicle = veh;
            isoccupied = true;

            cout << "Car with number " << veh->number << " parked at spot " << number << endl;
            return true;
        }
        bool hasvehicle(const string &num) const{
            return isoccupied && parkedvehicle->number==num;
        }
        int getnumber(){
            return this->number;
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
        // Slot class mein add kar:
        bool isOccupied() const { return isoccupied; }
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
            if(!slot.isOccupied() && slot.canfit(veh)){
                return &slot;
            }
        }
        return nullptr;
    }
};
class Floor{
    private:
    int floorNumber;
    vector<Slot> slots;
    FirstFitStrategy strat;
    public:
    Floor(int num,int n):floorNumber(num){
        for(int i=1;i<=n;i++){
            bool evsupported = (i%2==0);
            Size size = static_cast<Size>((i%3));
            slots.push_back(Slot(i,size,evsupported));
        }
    }
    Slot* findSlot( vehicle* veh){
        return strat.findSlot(slots, veh);
    }
    int getFloorNumber()const{
        return floorNumber;
    }

};
class ParkingResult {
private:
    int slotNumber;
    int floorNumber;
public:
    ParkingResult(int s, int f)
        : slotNumber(s), floorNumber(f) {}

    int getSlotNumber() const { return slotNumber; }
    int getFloorNumber() const { return floorNumber; }
};
class ParkingLot{
    vector<Floor>floors;
    unordered_map<string, Slot*> vehicleMap;
    public:
    //add the slots to the parking lot
    ParkingLot(int numFloors,int slotsPerFloor){
        for(int i=1;i<=numFloors;i++){
            floors.emplace_back(i,slotsPerFloor);
        }
    }
    optional<ParkingResult> parkveh(vehicle* veh){
        string num = veh->number;
        auto it = vehicleMap.find(num);
        if(it != vehicleMap.end()){
            cout << "Car with number " << num
                << " is already parked at spot "
                << it->second->getnumber() << endl;
            return nullopt;
        }

        for(auto &floor : floors){
            Slot* slot = floor.findSlot(veh);

            if(slot && slot->park(veh)){
                vehicleMap[num] = slot;
                cout << "Car " << num 
                << " parked at Floor " << floor.getFloorNumber()
                << ", Slot " << slot->getnumber() << endl;
                return ParkingResult(slot->getnumber(), floor.getFloorNumber());
            }
        }

        cout << "No available parking spot for car with number " << veh->number << endl;
        return nullopt;
    }    
    void unparkveh(string number){
        auto it = vehicleMap.find(number);
        if(it == vehicleMap.end()){
            cout << "Car with number " << number
                << " not found in any parking spot" << endl;
            return;
        }

        Slot* slot = it->second;
        slot->remove();
        vehicleMap.erase(it);
    }
};

class Ticket{
    private:
        string vehicleNumber;
        int slotNumber;
        int floorNumber;
        time_t entryTime;
        string ticketID;  // could be generated using a combination of vehicle number and timestamp
    public:
        Ticket(string num, int slotNum, int floorNum) : vehicleNumber(num), slotNumber(slotNum), floorNumber(floorNum) {
            entryTime = time(0); // current time
            ticketID =TicketIDGenerator::generateID(); // simple ticket ID generation
        }
        string getTicketID() const {
            return ticketID;
        }
        time_t getEntryTime() const {
            return entryTime;
        }
        int getslotNumber() const {
            return slotNumber;
        }
        int getFloorNumber() const {
            return floorNumber;
        }
        string getVehicleNumber() const {
            return vehicleNumber;
        }
};
class TicketManager {
private:
    unordered_map<string, unique_ptr<Ticket>> ticketMap;
public:
    Ticket* generateTicket(string number, int slotNum, int floorNum) {
        auto ticket = make_unique<Ticket>(number, slotNum, floorNum);
        string id = ticket->getTicketID();
        Ticket* raw = ticket.get();
        ticketMap[id] = move(ticket);
        return raw;
    }

    Ticket* getTicket(string ticketID) {
        auto it = ticketMap.find(ticketID);
        if (it == ticketMap.end()) return nullptr;
        return it->second.get();
    }

    void removeTicket(string ticketID) {
        ticketMap.erase(ticketID);
    }
};
class EntryGate {
private:
    ParkingLot &lot;
    TicketManager &ticketManager;
public:
    EntryGate(ParkingLot &l, TicketManager &tm)
        : lot(l), ticketManager(tm) {}

    Ticket* parkVehicle(vehicle &veh) {
        auto result = lot.parkveh(&veh);
        if (!result.has_value()) return nullptr;
        return ticketManager.generateTicket(
            veh.number,
            result->getSlotNumber(),
            result->getFloorNumber()
        );
    }
};
class PricingStrategy {
public:
    virtual int calculatePrice(time_t entry, time_t exit) = 0;
    virtual ~PricingStrategy() {}
};

class HourlyPricing : public PricingStrategy {
public:
    int calculatePrice(time_t entry, time_t exit) override {
        double seconds = difftime(exit, entry);

        int hours = ceil(seconds / 3600.0);  // round up
        return hours * 10; // ₹10 per hour
    }
};

class ExitGate {
private:
    ParkingLot &lot;
    TicketManager &ticketManager;
    PricingStrategy &pricing;

public:
    ExitGate(ParkingLot &l, TicketManager &tm, PricingStrategy &p)
        : lot(l), ticketManager(tm), pricing(p) {}

    int exitVehicle(const string &ticketID) {

        // 1. fetch ticket
        Ticket* ticket = ticketManager.getTicket(ticketID);
        if (!ticket) {
            cout << "Invalid ticket or vehicle already exited.\n";
            return -1;
        }

        // 2. calculate time + price (data copy karo PEHLE delete se)
        time_t entryTime = ticket->getEntryTime();      // copy
        string vehicleNumber = ticket->getVehicleNumber(); // copy
        time_t exitTime = time(0);

        int price = pricing.calculatePrice(entryTime, exitTime);

        // 3. unpark
        lot.unparkveh(vehicleNumber);

        // 4. cleanup (ticket delete hota hai yahan)
        ticketManager.removeTicket(ticketID);

        // ticket pointer ab dangling hai — use mat karo iske baad

        cout << "Vehicle exited. Price: Rs." << price << endl;

        return price;
    }
};

int main() {

    // 🔧 Setup system
    ParkingLot lot(2, 5);  // 2 floors, 5 slots each
    TicketManager ticketManager;
    HourlyPricing pricing;

    EntryGate entryGate(lot, ticketManager);
    ExitGate exitGate(lot, ticketManager, pricing);

    // 🚗 Vehicles
    vehicle v1("KA01", SMALL, false);
    vehicle v2("KA02", MEDIUM, false);
    vehicle v3("KA03", LARGE, true);

    cout << "\n--- ENTRY ---\n";

    // 🎟 Entry — ticketID store karo, raw pointer nahi
    string id1, id2, id3;

    Ticket* t1 = entryGate.parkVehicle(v1);
    if (t1) id1 = t1->getTicketID();

    Ticket* t2 = entryGate.parkVehicle(v2);
    if (t2) id2 = t2->getTicketID();

    Ticket* t3 = entryGate.parkVehicle(v3);
    if (t3) id3 = t3->getTicketID();

    // ❌ Duplicate test
    Ticket* t4 = entryGate.parkVehicle(v1);

    // 📋 Print tickets
    if (!id1.empty()) cout << "Ticket1 ID: " << id1 << endl;
    if (!id2.empty()) cout << "Ticket2 ID: " << id2 << endl;
    if (!id3.empty()) cout << "Ticket3 ID: " << id3 << endl;

    cout << "\n--- EXIT ---\n";

    sleep(2);

    // 🚪 Exit — string ID use karo, pointer nahi
    if (!id1.empty()) {
        int price = exitGate.exitVehicle(id1);
        cout << "Paid: " << price << endl;
        id1.clear();  // mark as exited
    }

    // ❌ Invalid ticket test
    exitGate.exitVehicle("INVALID_ID");

    // ❌ Double exit test — id1 clear ho chuka hai, enter nahi karega
    if (!id1.empty()) {
        exitGate.exitVehicle(id1);
    } else {
        cout << "Double exit prevented: ticket already used.\n";
    }

    return 0;
}