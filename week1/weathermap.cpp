#include <iostream>
#include <map>
using namespace std;

int main() {
    map<string, pair<double, char>> weather = {
        {"Monday",    {5.2, 'R'}},
        {"Tuesday",   {12.5, 'S'}},
        {"Wednesday", {18.0, 'C'}},
        {"Thursday",  {22.3, 'S'}},
        {"Friday",    {9.8, 'R'}},
        {"Saturday",  {15.0, 'C'}},
        {"Sunday",    {25.6, 'S'}}
    };

    double sum = 0;

    cout << "Day\tTemp\tCondition\n";
    cout << "---------------------------\n";

    for (const auto &entry : weather) {
        cout << entry.first << "\t" 
             << entry.second.first << "°C\t"
             << entry.second.second << endl;
        sum += entry.second.first;
    }

    double avg = sum / weather.size();
    cout << "\nAverage temperature: " << avg << "°C\n";

    return 0;
}
