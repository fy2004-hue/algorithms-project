#include <iostream>
#include <vector>
#include <string>
#include <algorithm> // For swap function

using namespace std;

// Structure to store shelter information
struct Shelter {
    string name;
    int distance; // Distance from the disaster zone
};

// Structure to store vehicle information
struct Vehicle {
    string id;
    int capacity;
    int responseTime; // Time taken for the vehicle to reach a shelter
};

// Function to perform Merge Sort on shelters by distance
void merge(vector<Shelter>& shelters, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<Shelter> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = shelters[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = shelters[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].distance <= R[j].distance) {
            shelters[k] = L[i];
            i++;
        } else {
            shelters[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        shelters[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        shelters[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(vector<Shelter>& shelters, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(shelters, left, mid);
        mergeSort(shelters, mid + 1, right);
        merge(shelters, left, mid, right);
    }
}

// Function to display the sorted list of shelters
void displayShelters(const vector<Shelter>& shelters) {
    cout << "\nSorted Shelters by Distance:\n";
    for (const auto& shelter : shelters) {
        cout << "Name: " << shelter.name << ", Distance: " << shelter.distance << " km" << endl;
    }
}

// Function to perform Heap Sort on vehicles by response time
void heapify(vector<Vehicle>& vehicles, int n, int i) {
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && vehicles[left].responseTime < vehicles[largest].responseTime)
        largest = left;

    if (right < n && vehicles[right].responseTime < vehicles[largest].responseTime)
        largest = right;

    if (largest != i) {
        swap(vehicles[i], vehicles[largest]);
        heapify(vehicles, n, largest);
    }
}

void heapSort(vector<Vehicle>& vehicles) {
    int n = vehicles.size();
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(vehicles, n, i);
    }

    for (int i = n - 1; i > 0; i--) {
        swap(vehicles[0], vehicles[i]);
        heapify(vehicles, i, 0);
    }
}

// Function to allocate vehicles to shelters based on vehicle priority
void allocateVehiclesToShelters(vector<Vehicle>& vehicles, vector<Shelter>& shelters) {
    cout << "\nVehicle Allocation:\n";
    heapSort(vehicles); // Sorting vehicles based on response time

    int vehicleIndex = 0;
    for (const auto& shelter : shelters) {
        if (vehicleIndex < vehicles.size()) {
            cout << "Allocating vehicle " << vehicles[vehicleIndex].id << " (Response Time: " 
                 << vehicles[vehicleIndex].responseTime << " minutes) to " << shelter.name 
                 << " (Distance: " << shelter.distance << " km)\n";
            vehicleIndex++;
        } else {
            cout << "No vehicles left for " << shelter.name << "\n";
        }
    }
}

// Function to perform Bubble Sort for dynamic re-evaluation
void bubbleSort(vector<Shelter>& shelters) {
    int n = shelters.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (shelters[j].distance > shelters[j + 1].distance) {
                swap(shelters[j], shelters[j + 1]);
            }
        }
    }
}

int main() {
    vector<Shelter> shelters;
    vector<Vehicle> vehicles;

    int numShelters, numVehicles;

    // إدخال عدد الملاجئ
    cout << "Enter the number of shelters: ";
    cin >> numShelters;

    // إدخال بيانات الملاجئ
    for (int i = 0; i < numShelters; i++) {
        Shelter shelter;
        cout << "Enter name of shelter " << i + 1 << ": ";
        cin >> shelter.name;
        cout << "Enter distance of " << shelter.name << " from the disaster zone (in km): ";
        cin >> shelter.distance;
        shelters.push_back(shelter);
    }

    // إدخال عدد المركبات
    cout << "Enter the number of vehicles: ";
    cin >> numVehicles;

    // إدخال بيانات المركبات
    for (int i = 0; i < numVehicles; i++) {
        Vehicle vehicle;
        cout << "Enter vehicle " << i + 1 << " ID: ";
        cin >> vehicle.id;
        cout << "Enter capacity of " << vehicle.id << ": ";
        cin >> vehicle.capacity;
        cout << "Enter response time (in minutes) for " << vehicle.id << ": ";
        cin >> vehicle.responseTime;
        vehicles.push_back(vehicle);
    }

    // عرض الملاجئ غير مرتبة
    cout << "\nUnsorted Shelters:\n";
    for (const auto& shelter : shelters) {
        cout << "Name: " << shelter.name << ", Distance: " << shelter.distance << " km" << endl;
    }

    // ترتيب الملاجئ حسب المسافة باستخدام Merge Sort
    mergeSort(shelters, 0, shelters.size() - 1);

    // عرض الملاجئ بعد الترتيب
    displayShelters(shelters);

    // تخصيص المركبات للملاجئ
    allocateVehiclesToShelters(vehicles, shelters);

    // إعادة التقييم باستخدام Bubble Sort إذا حدث تغيير
    cout << "\nRe-evaluating shelter priorities due to a change...\n";
    shelters[2].distance = 6; // مثال على تغيير المسافة
    bubbleSort(shelters); // إعادة ترتيب الملاجئ

    // عرض الملاجئ بعد إعادة التقييم
    displayShelters(shelters);

    return 0;
}
