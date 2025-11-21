#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
using namespace std;

// --------------------- TEMPLATE: AVERAGE CALCULATION --------------------
template<typename T>
T calculateAverage(T* arr, int size) {
    if (size == 0)
        throw runtime_error("Cannot calculate average: no readings.");

    T sum = 0;
    for (int i = 0; i < size; i++)
        sum += arr[i];

    return sum / size;
}

// --------------------- WEATHER STATION CLASS ----------------------------
class WeatherStation {
private:
    string location;
    float* readings;
    int size;
    int capacity;

public:
    WeatherStation(string loc = "Unknown") {
        location = loc;
        capacity = 10;
        size = 0;
        readings = new float[capacity];
    }

    ~WeatherStation() {
        delete[] readings;
    }

    // Expand array when needed
    void resize() {
        capacity *= 2;
        float* newArr = new float[capacity];

        for (int i = 0; i < size; i++)
            newArr[i] = readings[i];

        delete[] readings;
        readings = newArr;
    }

    // ---------------- ADD READING ----------------
    void addReading(float value) {
        if (size == capacity)
            resize();

        readings[size++] = value;
    }

    // ---------------- PRINT READINGS ----------------
    void printReadings() const {
        cout << "Readings: ";
        for (int i = 0; i < size; i++)
            cout << readings[i] << " ";
        cout << endl;
    }

    // ---------------- SAVE TO FILE ----------------
    void saveToFile(string filename) {
        try {
            ofstream file(filename);
            if (!file)
                throw runtime_error("Error opening file for writing.");

            file << location << endl;
            for (int i = 0; i < size; i++)
                file << readings[i] << " ";

            file.close();
            cout << "Saved to file: " << filename << endl;

        } catch (const exception& e) {
            cerr << "File error: " << e.what() << endl;
        }
    }

    // ---------------- RECONSTRUCT FROM FILE ----------------
    static WeatherStation loadFromFile(string filename) {
        try {
            ifstream file(filename);
            if (!file)
                throw runtime_error("Error opening file for reading.");

            string loc;
            getline(file, loc);

            WeatherStation ws(loc);

            float value;
            while (file >> value)
                ws.addReading(value);

            file.close();
            return ws;

        } catch (const exception& e) {
            cerr << "File error: " << e.what() << endl;
            return WeatherStation("Error");
        }
    }

    // ---------------- GETTERS ----------------
    int getSize() const { return size; }
    float* getArray() const { return readings; }
    string getLocation() const { return location; }
};

// ------------------------------ MAIN ------------------------------------
int main() {
    WeatherStation ws("Lahti");

    ws.addReading(22.5);
    ws.addReading(24.0);
    ws.addReading(26.3);
    ws.addReading(21.8);
    ws.addReading(25.7);

    // Print
    cout << "Location: " << ws.getLocation() << endl;
    ws.printReadings();

    // Sort using STL
    sort(ws.getArray(), ws.getArray() + ws.getSize());

    // Count above 25°C
    int countAbove25 = count_if(
        ws.getArray(),
        ws.getArray() + ws.getSize(),
        [](float x) { return x > 25.0f; }
    );

    // Average using template
    try {
        float avg = calculateAverage(ws.getArray(), ws.getSize());
        cout << "Average: " << avg << endl;
    } catch (const exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    cout << "Readings above 25°C: " << countAbove25 << endl;

    // Save to file
    ws.saveToFile("lahti_readings.txt");

    // Reconstruct from file
    WeatherStation loaded = WeatherStation::loadFromFile("lahti_readings.txt");
    // loaded.printReadings(); // Optional debugging

    return 0;
}
