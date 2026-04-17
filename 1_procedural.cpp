

#include<bits/stdc++.h>
using namespace std;

void parkcar(string number,vector<string>& parkingspots){
    for(int i=0;i<parkingspots.size();i++){
        if(parkingspots[i]=="empty"){
            parkingspots[i]=number;
            cout<<"Car with number "<<number<<" parked at spot "<<i<<endl;
            return;
        }
    }
    cout<<"No available parking spot for car with number "<<number<<endl;
}
void unparkcar(string number,vector<string>&parkingspots){
    for(int i=0;i<parkingspots.size();i++){
        if(parkingspots[i]==number){
            parkingspots[i]="empty";
            cout<<"Car with number "<<number<<" unparked from spot "<<i<<endl;
            return;
        }
    }
    cout<<"Car with number "<<number<<" not found in any parking spot"<<endl;
}
int main(){
    vector<string>parkingspots(20,"empty");
    parkcar("KA-01-HH-1234",parkingspots);
    parkcar("KA-01-HH-9999",parkingspots);
    parkcar("KA-01-BB-0001",parkingspots);
    unparkcar("KA-01-HH-1234",parkingspots);
    parkcar("KA-01-HH-7777",parkingspots);
    parkcar("KA-01-HH-2701",parkingspots);
    parkcar("KA-01-HH-3141",parkingspots);
    return 0;

}