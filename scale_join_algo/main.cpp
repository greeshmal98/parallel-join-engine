#include <iostream>
#include <vector>
#include <thread>
#include <chrono>
#include <unordered_map>
#include <mutex>

// Structure to represent a purchase
struct Purch {
    double amnt;
    // Add other purchase attributes as needed
};

// Structure to represent a customer user
struct Cust_user {
    int Cust_userID;
    std::string usrname;
    std::vector<Purch> purchases;
    // Add other user attributes as needed
};

// Structure to hold the hash tables and mutexes for user and purchase data
struct Hashing_Table {
    std::unordered_map<int, Cust_user> userBuckets;
    std::unordered_map<int, Purch> purchaseBuckets;
    std::mutex userMutex;     // Mutex for user data
    std::mutex purchaseMutex; // Mutex for purchase data
};

// Function to populate the user hash table with sample data
void buildUserHashTable(Hashing_Table& hashTable) {
    for (int i = 1; i <= 3; ++i) {
        Cust_user user;
        user.Cust_userID = i;
        user.usrname = "User" + std::to_string(i);

        for (int j = 0; j < 2; ++j) {
            Purch purchase;
            purchase.amnt = (i * 10) + (j * 5);
            user.purchases.push_back(purchase);
        }

        // Lock the user mutex to protect access to user data during modification
        std::lock_guard<std::mutex> lock(hashTable.userMutex);
        hashTable.userBuckets[i] = user;
    }
}

// Function to populate the purchase hash table with sample data
void buildPurchaseHashTable(Hashing_Table& hashTable) {
    for (int i = 1; i <= 3; ++i) {
        Purch purchase;
        purchase.amnt = i * 25;

        // Lock the purchase mutex to protect access to purchase data during modification
        std::lock_guard<std::mutex> lock(hashTable.purchaseMutex);
        hashTable.purchaseBuckets[i] = purchase;
    }
}

// Function that represents the work done by each thread
void Join_parallel_Func(Hashing_Table& hashTable, int threadID) {
    auto startTime = std::chrono::high_resolution_clock::now();

    // Iterate over the user hash table
    for (const auto& userEntry : hashTable.userBuckets) {
        int userID = userEntry.first;
        const Cust_user& user = userEntry.second;

        // Lock the purchase mutex to protect access to purchase data during reading
        std::lock_guard<std::mutex> lock(hashTable.purchaseMutex);

        // Check if a purchase entry exists for the current user
        auto purchaseIt = hashTable.purchaseBuckets.find(userID);
        if (purchaseIt != hashTable.purchaseBuckets.end()) {
            const Purch& purchase = purchaseIt->second;
            // Output user's name and the amount of purchases made
            std::cout << "Thread " << threadID << ": " << user.usrname << " made purchases worth $" << purchase.amnt << std::endl;
        }
    }

    auto endTime = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime);
    std::cout << "Thread " << threadID << " time for execution: " << duration.count() << " milliseconds" << std::endl;
}

int main() {
    // Get the number of available hardware threads
    const int numThreads = std::thread::hardware_concurrency();
    Hashing_Table hashTable;

    // Populate user and purchase hash tables with sample data
    buildUserHashTable(hashTable);
    buildPurchaseHashTable(hashTable);

    // Create a vector to store thread objects
    std::vector<std::thread> threads;
    for (int i = 1; i <= numThreads; ++i) {
        // Create threads and pass the function, reference to the hash table, and thread ID
        threads.emplace_back(Join_parallel_Func, std::ref(hashTable), i);
    }

    // Wait for all threads to finish
    for (auto& thread : threads) {
        thread.join();
    }

    return 0;
}
