![Language](https://img.shields.io/badge/Language-C++-blue.svg)
![Core](https://img.shields.io/badge/Core-Windows_Internals-red.svg)

---

## 📂 Virtual Address Descriptor (VAD) Tracker

### 📝 Description
In high-performance enterprise systems, relying on standard C++ `new` or `malloc` is often too inefficient for massive data structures. The Windows Memory Manager handles memory by abstracting physical RAM into a Virtual Address Space. To track which process owns which block of memory, the Kernel uses a hidden, self-balancing binary tree called the Virtual Address Descriptor (VAD) Tree. This program manually interacts with the Memory Manager using the native `VirtualAlloc` API to orchestrate the exact memory mechanisms used by top-tier database engines and hypervisors.

### 🎯 Objective
To tangibly observe the complete lifecycle of virtual memory management by explicitly Reserving, Committing, and Freeing memory blocks, and tracking their corresponding state transitions directly inside the Kernel's VAD tree.

### 🧠 Major Underlying Concepts
* **Virtual Memory States:** Understanding the critical difference between Free (available), Reserved (virtual address space claimed without using actual physical RAM, ideal for planning massive structures), and Committed (physically backed by RAM or the pagefile, allowing data to be written).
* **The VAD Tree & Demand Paging:** A foundational kernel structure that tracks all memory allocations, protection flags (e.g., `PAGE_READWRITE`), and memory types for a process. It facilitates "lazy" evaluation, only constructing actual page tables when a thread tries to reference the memory page.
* **Direct OS Memory Management:** Bypassing standard compiler memory allocation to explicitly call `VirtualAlloc` and `VirtualFree`, taking direct control over the physical hardware backing of virtual addresses.
* **Security & Forensics:** Recognizing that VADs provide a "process-eye view" of physical memory, heavily utilized in debugging (catching memory leaks) and malware analysis (identifying code injection in unauthorized `PAGE_EXECUTE_READWRITE` sections).

### 🛠️ Tool Usage & Physical Justification
* **Tool Used:** Sysinternals VMMap
* **What to Look For:** Run the program and note the base hex memory address of the 1MB allocation printed in the console. Open VMMap, target the process, and locate that exact address in the bottom "Details" pane.
* **Physical Justification:** 1. Upon the `MEM_RESERVE` instruction, VMMap displays the address with its protection state marked as "Reserved" and a completely blank "Committed" column, proving the OS claimed the address without wasting physical RAM.
  2. Upon triggering the `MEM_COMMIT` instruction, refreshing VMMap (F5) shows the "Committed" column instantly populating with `1024 K`, visually confirming the OS just mapped the virtual addresses to physical hardware.
  3. Upon triggering the `MEM_RELEASE` instruction, the entire address block completely vanishes from VMMap, confirming the Memory Manager successfully deleted the VAD entry and returned the RAM to the Free pool.

---
