#include<iostream>
#include<iomanip>
using namespace std;

int main()
{
    string area[20];
    int slotNo[20];
    int available[20];
    int distance[20];

    int index = 0;

    // Initialize Parking Areas A and B with 10 slots each
    for(char ch='A'; ch<='B'; ch++)
    {
        for(int j=1; j<=10; j++)
        {
            area[index] = ch;
            slotNo[index] = j;
            available[index] = 1;
            distance[index] = j * 5;
            index++;
        }
    }

    cout<<"\n=====================================================\n";
    cout<<"         SMART CAMPUS PARKING MANAGEMENT SYSTEM       \n";
    cout<<"=====================================================\n";

    cout<<"\n--------------- INITIAL PARKING STATUS ---------------\n";

    for(char ch='A'; ch<='B'; ch++)
    {
        cout<<"\nAREA "<<ch<<" :\n";
        cout<<"-----------------------------------\n";

        for(int i=0;i<20;i++)
        {
            if(area[i]==string(1,ch))
            {
                cout<<"Slot "
                    <<setw(2)<<slotNo[i]
                    <<"  |  Status: Available"
                    <<"  |  Distance: "
                    <<setw(2)<<distance[i]<<" m\n";
            }
        }
    }

    int occupiedCount;

    cout<<"\n=====================================================\n";
    cout<<"Enter Number of Occupied Slots to Update: ";
    cin>>occupiedCount;

    for(int i=0;i<occupiedCount;i++)
    {
        string occArea;
        int occSlot;

        cout<<"\nUpdate Occupied Slot "<<i+1<<endl;

        cout<<"Enter Area (A/B): ";
        cin>>occArea;

        cout<<"Enter Slot Number (1-10): ";
        cin>>occSlot;

        for(int j=0;j<20;j++)
        {
            if(area[j]==occArea && slotNo[j]==occSlot)
            {
                available[j]=0;
                break;
            }
        }
    }

    cout<<"\n=============== UPDATED PARKING STATUS ===============\n";

    for(char ch='A'; ch<='B'; ch++)
    {
        cout<<"\nAREA "<<ch<<" :\n";
        cout<<"-----------------------------------\n";

        for(int i=0;i<20;i++)
        {
            if(area[i]==string(1,ch))
            {
                cout<<"Slot "
                    <<setw(2)<<slotNo[i]
                    <<"  |  Status: ";

                if(available[i]==1)
                    cout<<"Available ";
                else
                    cout<<"Occupied  ";

                cout<<" |  Distance: "
                    <<setw(2)<<distance[i]<<" m\n";
            }
        }
    }

    string desiredArea;

    cout<<"\n=====================================================\n";
    cout<<"Enter Desired Parking Area (A/B): ";
    cin>>desiredArea;

    int minDistance=9999;
    int foundIndex=-1;

    for(int i=0;i<20;i++)
    {
        if(area[i]==desiredArea && available[i]==1)
        {
            if(distance[i]<minDistance)
            {
                minDistance=distance[i];
                foundIndex=i;
            }
        }
    }

    cout<<"\n=====================================================\n";

    if(foundIndex!=-1)
    {
        cout<<"        NEAREST AVAILABLE PARKING SLOT FOUND          \n";
        cout<<"=====================================================\n";

        cout<<"Parking Area   : "<<area[foundIndex]<<endl;
        cout<<"Slot Number    : "<<slotNo[foundIndex]<<endl;
        cout<<"Distance       : "<<distance[foundIndex]<<" meters"<<endl;

        available[foundIndex]=0;
    }
    else
    {
        cout<<"No Parking Available in Desired Area.\n";
    }

    cout<<"\n=====================================================\n";
    cout<<"          FINAL UPDATED PARKING AVAILABILITY          \n";
    cout<<"=====================================================\n";

    for(char ch='A'; ch<='B'; ch++)
    {
        cout<<"\nAREA "<<ch<<" :\n";
        cout<<"-----------------------------------\n";

        for(int i=0;i<20;i++)
        {
            if(area[i]==string(1,ch))
            {
                cout<<"Slot "
                    <<setw(2)<<slotNo[i]
                    <<"  |  ";

                if(available[i]==1)
                    cout<<"Available";
                else
                    cout<<"Occupied ";

                cout<<"\n";
            }
        }
    }

    cout<<"\n=====================================================\n";
    cout<<"      THANK YOU FOR USING PARKING MANAGEMENT SYSTEM   \n";
    cout<<"=====================================================\n";

    return 0;
}