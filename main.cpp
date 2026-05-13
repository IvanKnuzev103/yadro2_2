#include <iostream>
#include <fstream>
#include <vector>
#include <queue>
#include <deque>
#include <sstream>
#include <algorithm>

using namespace std;

struct Item { 
    int id; 
    int type;
};

struct Machine { 
    int id; 
    long long busy_until = 0; 
    deque<Item> queue; 
};

enum EventType { FINISH = 0, START = 1, WAIT = 2, READY = 3 };

struct Event {
    long long time;
    EventType type;
    int item_id;
    int op_type;
    int machine_id;
    int p_count = 0;

    bool operator>(const Event &other) const {
        if (time != other.time) return time > other.time;
        return type > other.type;
    }
};

int M, N, total_items, finished_count = 0;
vector<vector<int>> T;
vector<Machine> machines;

void exit_err(const string &line) { if (!line.empty()) cout << line << endl; exit(0); }

int choose_machine(int next_op_type, long long now) {
    int best = -1;
    long long min_wait = -1;
    for (int j = 0; j < N; j++) {
        long long wt = 0;
        if (machines[j].busy_until > now) wt += (machines[j].busy_until - now);
        for (auto &it : machines[j].queue) {
            wt += T[it.type][j];
        }

        if (best == -1 || wt < min_wait) {
            min_wait = wt;
            best = j;
        } else if (wt == min_wait && j < best) {
            best = j;
        }
    }
    return best;
}

int main(int argc, char* argv[]) {
    if (argc < 2) return 0;
    ifstream file(argv[1]);
    if (!file.is_open()) return 0;

    string line;
    if (!getline(file, line)) return 0;
    stringstream ss(line);
    if (!(ss >> M >> N)) exit_err(line);

    T.assign(M - 1, vector<int>(N));
    for (int i = 0; i < M - 1; i++) {
        if (!getline(file, line)) exit_err("");
        stringstream ss_t(line);
        for (int j = 0; j < N; j++) if (!(ss_t >> T[i][j])) exit_err(line);
    }

    machines.resize(N);
    int counter = 0;
    for (int j = 0; j < N; j++) {
        machines[j].id = j;
        if (!getline(file, line)) exit_err("");
        stringstream ss_q(line);
        int q; if (!(ss_q >> q)) exit_err(line);
        for (int p = 0; p < q; p++) {
            int t; if (!(ss_q >> t)) exit_err(line);
            machines[j].queue.push_back({counter++, t});
        }
    }
    total_items = counter;

    priority_queue<Event, vector<Event>, greater<Event>> events;
    for (int j = 0; j < N; j++) {
        if (!machines[j].queue.empty()) {
            Item it = machines[j].queue.front();
            machines[j].queue.pop_front();
            events.push({0, START, it.id, it.type, j});
        }
    }

    while (!events.empty()) {
        Event e = events.top();
        events.pop();

        if (e.type == FINISH) {
            cout << "finish " << e.time << " " << e.item_id << " " << e.op_type << " " << e.machine_id << endl;
            
            if (!machines[e.machine_id].queue.empty()) {
                Item next = machines[e.machine_id].queue.front();
                machines[e.machine_id].queue.pop_front();
                events.push({e.time, START, next.id, next.type, e.machine_id});
            }

            int next_type = e.op_type + 1;
            if (next_type == M - 1) {
                events.push({e.time, READY, e.item_id, next_type, e.machine_id});
            } else {
                int target = choose_machine(next_type, e.time);
                if (machines[target].busy_until <= e.time && machines[target].queue.empty()) {
                    events.push({e.time, START, e.item_id, next_type, target});
                } else {
                    int p_count = (int)machines[target].queue.size();
                    machines[target].queue.push_back({e.item_id, next_type});
                    events.push({e.time, WAIT, e.item_id, next_type, target, p_count});
                }
            }
        } else if (e.type == START) {
            cout << "start " << e.time << " " << e.item_id << " " << e.op_type << " " << e.machine_id << endl;
            machines[e.machine_id].busy_until = e.time + T[e.op_type][e.machine_id];
            events.push({machines[e.machine_id].busy_until, FINISH, e.item_id, e.op_type, e.machine_id});
        } else if (e.type == WAIT) {
            cout << "wait " << e.time << " " << e.item_id << " " << e.op_type << " " << e.machine_id << " " << e.p_count << endl;
        } else if (e.type == READY) {
            cout << "ready " << e.time << " " << e.item_id << " " << e.machine_id << endl;
            finished_count++;
            if (finished_count == total_items) {
                cout << "stop " << e.time << endl;
                return 0;
            }
        }
    }
    return 0;
}