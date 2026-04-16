#include<iostream>
#include<vector>
#include<queue>
#include<climits>
using namespace std;

#define INF INT_MAX

vector<pair<int,int>> graph[35];
int available[35];

// Landmarks (0–10)
string landmarks[] = {
    "Entrance", "SJT", "PRP", "PRP Annex", "SJT Annex",
    "SJT Foodys", "Foodys", "SMV", "TT", "Library", "Architecture"
};

// Dijkstra
vector<int> dijkstra(int src, int n) {
    vector<int> dist(n, INF);
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;

    dist[src] = 0;
    pq.push({0, src});

    while(!pq.empty()) {
        auto top = pq.top(); pq.pop();
        int node = top.second;

        for(auto it : graph[node]) {
            int adj = it.first;
            int weight = it.second;

            if(dist[node] + weight < dist[adj]) {
                dist[adj] = dist[node] + weight;
                pq.push({dist[adj], adj});
            }
        }
    }
    return dist;
}

int main() {

    int totalNodes = 31;

    // Initialize all slots (11–30)
    for(int i=11;i<=30;i++) available[i] = 1;

    // Connect landmarks (0–10)
    for(int i=0;i<10;i++) {
        graph[i].push_back({i+1, 5});
        graph[i+1].push_back({i, 5});
    }

    // 🔹 Area A (11–20) connected near SJT
    for(int i=11;i<=20;i++) {
        int weight = (i - 10) * 2; // different distances
        graph[1].push_back({i, weight});
        graph[i].push_back({1, weight});
    }

    // 🔹 Area B (21–30) connected near Foodys
    for(int i=21;i<=30;i++) {
        int weight = (i - 20) * 2;
        graph[5].push_back({i, weight});
        graph[i].push_back({5, weight});
    }

    int choice;

    do {
        cout<<"\n===== SMART CAMPUS PARKING SYSTEM =====\n";
        cout<<"1. View All Slots\n";
        cout<<"2. View Available Slots\n";
        cout<<"3. Mark Slot as Occupied\n";
        cout<<"4. Find & Book Parking\n";
        cout<<"5. Exit\n";
        cout<<"Enter choice: ";
        cin>>choice;

        switch(choice) {

        case 1: {
            cout<<"\nAll Parking Slots:\n";

            cout<<"\n--- Area A ---\n";
            for(int i=11;i<=20;i++) {
                cout<<"Slot "<<i-10<<" : "
                    <<(available[i] ? "Available" : "Occupied")<<"\n";
            }

            cout<<"\n--- Area B ---\n";
            for(int i=21;i<=30;i++) {
                cout<<"Slot "<<i-20<<" : "
                    <<(available[i] ? "Available" : "Occupied")<<"\n";
            }
            break;
        }

        case 2: {
            cout<<"\nAvailable Slots:\n";

            cout<<"\n--- Area A ---\n";
            for(int i=11;i<=20;i++)
                if(available[i])
                    cout<<"Slot "<<i-10<<"\n";

            cout<<"\n--- Area B ---\n";
            for(int i=21;i<=30;i++)
                if(available[i])
                    cout<<"Slot "<<i-20<<"\n";

            break;
        }

        case 3: {
            char area;
            int slot;

            cout<<"Enter Area (A/B): ";
            cin>>area;
            cout<<"Enter Slot Number (1-10): ";
            cin>>slot;

            int node;
            if(area=='A') node = 10 + slot;
            else if(area=='B') node = 20 + slot;
            else {
                cout<<"Invalid area\n";
                break;
            }

            if(slot>=1 && slot<=10) {
                available[node] = 0;
                cout<<"Slot marked as occupied\n";
            } else {
                cout<<"Invalid slot\n";
            }
            break;
        }

        case 4: {
            cout<<"\nSelect Your Nearest Landmark:\n";
            for(int i=0;i<=10;i++) {
                cout<<i<<" - "<<landmarks[i]<<endl;
            }

            int locChoice;
            cin>>locChoice;

            if(locChoice < 0 || locChoice > 10) {
                cout<<"Invalid location\n";
                break;
            }

            vector<int> dist = dijkstra(locChoice, totalNodes);

            cout<<"\nParking Slots with Distance:\n";

            // 🔹 Show ALL slots
            cout<<"\n--- Area A ---\n";
            for(int i=11;i<=20;i++) {
                cout<<"Slot "<<i-10
                    <<" | Distance: "<<dist[i]<<" m"
                    <<" | Status: "<<(available[i] ? "Available" : "Occupied")
                    <<"\n";
            }

            cout<<"\n--- Area B ---\n";
            for(int i=21;i<=30;i++) {
                cout<<"Slot "<<i-20
                    <<" | Distance: "<<dist[i]<<" m"
                    <<" | Status: "<<(available[i] ? "Available" : "Occupied")
                    <<"\n";
            }

            // 🔹 Find best available slot
            int bestNode = -1;
            int minDist = INF;

            for(int i=11;i<=30;i++) {
                if(available[i] && dist[i] < minDist) {
                    minDist = dist[i];
                    bestNode = i;
                }
            }

            if(bestNode == -1) {
                cout<<"\nNo slots available\n";
                break;
            }

            char bestArea = (bestNode<=20)?'A':'B';
            int bestSlot = (bestNode<=20)? bestNode-10 : bestNode-20;

            cout<<"\nRecommended Slot:\n";
            cout<<"Area "<<bestArea<<" - Slot "<<bestSlot
                <<" ("<<minDist<<" m)\n";

            int ch;
            cout<<"1. Take recommended\n2. Choose manually\n";
            cin>>ch;

            if(ch == 1) {
                available[bestNode] = 0;
                cout<<"Slot booked!\n";
            }
            else {
                char area;
                int slot;

                cout<<"Enter Area (A/B): ";
                cin>>area;
                cout<<"Enter Slot: ";
                cin>>slot;

                int node;
                if(area=='A') node = 10 + slot;
                else node = 20 + slot;

                if(available[node]) {
                    available[node] = 0;
                    cout<<"Slot booked!\n";
                } else {
                    cout<<"Invalid/Occupied\n";
                }
            }

            break;
        }

        case 5:
            cout<<"Exiting...\n";
            break;

        default:
            cout<<"Invalid choice\n";
        }

    } while(choice != 5);

    return 0;
}
