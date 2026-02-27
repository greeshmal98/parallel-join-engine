JOIN ALGORITHM IMPLEMENTATION AND OPTIMIZATION 
Parallel Processing of User and Purchase Data

Overview
This C++ program demonstrates the use of a hashing table to store user and purchase data. It utilizes the <unordered_map> container from the C++ Standard Template Library (STL) to implement the hashing table. The program also showcases parallel processing using C++ threads to perform operations on the data concurrently.

Key Components
Structures
Purch: Represents a purchase with a double amount. Additional attributes can be added as needed.
Cust_user: Represents a user with an int ID, a string username, and a vector of purchases. Additional attributes can be added as needed.
Hashing_Table: Contains two unordered maps for user and purchase data, along with mutexes to ensure thread-safe access.
Hashing Table
The Hashing_Table structure includes:

userBuckets: An unordered map to store user data with user ID as the key.

purchaseBuckets: An unordered map to store purchase data with user ID as the key.
userMutex: A mutex to protect access to user data during concurrent operations.

purchaseMutex: A mutex to protect access to purchase data during concurrent operations.
Functions

buildUserHashTable
Populates the user data in the hashing table with sample values.
Demonstrates the use of a lock guard to ensure thread safety when updating the user data.

buildPurchaseHashTable
Populates the purchase data in the hashing table with sample values.
Demonstrates the use of a lock guard to ensure thread safety when updating the purchase data.

Join_parallel_Func
Performs parallel processing on user and purchase data.
Demonstrates the use of a lock guard to protect access to purchase data during concurrent operations.
Outputs information about user purchases made.

Main Function
Initializes the hashing table and populates it with sample user and purchase data.
Spawns multiple threads to execute the Join_parallel_Func function concurrently.
Waits for all threads to finish before exiting.

Usage
Open Code::Blocks:

Launch Code::Blocks.
Create a New Project:

Go to File -> New -> Project....
Select "Console Application" and click "Go".
Choose "C++" as the programming language and click "Next >".
Choose a project title and location. Click "Next >".
Select "Console Application" again and click "Finish".
Add Source File:

In the project explorer, right-click on "Sources" and choose Add Files....
Select the C++ file containing this code and click "Add". (The main.cpp file in the scale_join_algo folder)
Configure Compiler:

Go to Project -> Build Options....
In the "Compiler settings" tab, ensure that the "Have g++ follow the C++11 ISO C++ language standard" option is selected.
Click "OK" to close the build options.
Build and Run:

Click the "Build and Run" button (green play button) or use the shortcut F9 to compile and run the program.
View Output:

The output of the program will be displayed in the "Build Log" or the "Console" window at the bottom of the Code::Blocks interface.
Concurrency and Mutexes

The program uses mutexes to ensure thread safety when accessing and updating shared data structures. The std::lock_guard is employed to automatically lock and unlock the mutex, preventing data races and ensuring the integrity of the user and purchase data.

Note: Ensure that your compiler supports C++11 features and threading. The -pthread flag is used with g++ to enable multithreading support.