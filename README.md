# DNS Server Implementation

This repository contains a C++ implementation of a Domain Name System (DNS) server or simulator. It utilizes various advanced data structures to efficiently manage, store, and look up DNS records.

## Data Structures Used

* **AVL Tree** (`AVLTree.h`, `AVLTree.cpp`): A self-balancing binary search tree used for ordered storage and fast lookups O(log n).
* **Trie** (`Trie.h`, `Trie.cpp`): A prefix tree structure, highly efficient for string and prefix-based fast retrievals, commonly used for domain name parsing.
* **Hash Map** (`HashMap.h`, `HashMap.cpp`): Provides average O(1) time complexity for rapid DNS record lookups by exact domain name matches.
* **LRU Cache** (`LRUCache.h`, `LRUCache.cpp`): A Least Recently Used cache mechanisms to store the most frequently or recently accessed DNS records to speed up repeated queries.

## Other Components

* **DNS Record** (`DNSRecord.h`): Defines the core structure of a DNS record.
* **File Handler** (`FileHandler.h`, `FileHandler.cpp`): Handles reading from and writing to the mock DNS records database (`dns_records.txt`).
* **Main Entry Point** (`main.cpp`): Drives the application logic and ties the data structures and file parsing together.

## How to Build and Run

To compile the application using `g++`, you can run the following command in your terminal:

```bash
g++ *.cpp -o dns
./dns
```
