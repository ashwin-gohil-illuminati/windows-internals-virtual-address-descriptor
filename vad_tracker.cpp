#include <windows.h>
#include <iostream>

/*
First refer the coursework for this program

Compilation instructions :
x86_64-w64-mingw32-g++ vad_tracker.cpp -o vad_tracker.exe -O0 -g -static

The above is compiled under linux and the executable is tested in windows enterprise ltsc vm.
This program is to be tested with a tool sysinternals VMMap to see the kernel's VAD tree.

*/

int main() {
    std::cout << "[*] Chapter 4: Virtual Address Descriptors (VAD) Tracker" << std::endl;
    
    // We request 1 Megabyte of memory
    SIZE_T allocationSize = 1024 * 1024; 
    
    // Step 1: RESERVE memory
    std::cout << "\n[*] 1. Reserving 1MB of Virtual Memory..." << std::endl;
    // Notice the MEM_RESERVE flag. We are claiming addresses, but using ZERO physical RAM.
    PVOID pAddress = VirtualAlloc(NULL, allocationSize, MEM_RESERVE, PAGE_READWRITE);
    
    if (pAddress == NULL) {
        std::cout << "[-] VirtualAlloc failed. Error: " << GetLastError() << std::endl;
        return 1;
    }
    
    std::cout << "[+] Memory Reserved at Base Address: " << pAddress << std::endl;
    std::cout << "[*] PAUSED. Open VMMap, select this process, and find this exact hex address." << std::endl;
    std::cout << "[*] Look at the 'Details' or 'State' column. It should say 'Reserved'." << std::endl;
    std::cout << "[*] Press Enter to Commit the memory..." << std::endl;
    std::cin.get();
    
    // Step 2: COMMIT memory
    std::cout << "\n[*] 2. Committing the reserved memory (asking OS for physical RAM backing)..." << std::endl;
    // Notice the MEM_COMMIT flag. We pass the EXACT same base address we reserved earlier.
    PVOID pCommitted = VirtualAlloc(pAddress, allocationSize, MEM_COMMIT, PAGE_READWRITE);
    
    std::cout << "[+] Memory Committed!" << std::endl;
    std::cout << "[*] PAUSED. Go to VMMap and press F5 (Refresh)." << std::endl;
    std::cout << "[*] Watch the state for our address change from 'Reserved' to 'Committed'." << std::endl;
    std::cout << "[*] Press Enter to Free the memory..." << std::endl;
    std::cin.get();
    
    // Step 3: FREE memory
    std::cout << "\n[*] 3. Freeing the memory back to the OS..." << std::endl;
    // MEM_RELEASE entirely deletes the VAD entry and returns the RAM.
    VirtualFree(pAddress, 0, MEM_RELEASE);
    
    std::cout << "[+] Memory Freed!" << std::endl;
    std::cout << "[*] PAUSED. Refresh VMMap (F5) one last time. The address block will vanish." << std::endl;
    std::cout << "[*] Press Enter to exit." << std::endl;
    std::cin.get();
    
    return 0;
}