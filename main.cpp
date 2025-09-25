#include "FCFSList.h"
#include "SortedList.h"
#include "Hospital.h"

#include <iostream>

// These are the "secret" print files. Testers have these exact copies of these
// functions.
template<class T>
std::ostream& operator<<(std::ostream& stream, const FCFSList<T>& l)
{
    static const int MAX_PRINT = 100;

    if(l.head->next == NULL) stream << "Empty";
    //
    int printLimit = 0;
    for(const FCFSNode<T>* n = l.head->next; n != NULL; n = n->next)
    {
        stream << n->item;
        if(n->next != NULL) stream << " -> ";
        //
        printLimit++;
        if(printLimit == MAX_PRINT)
        {
            stream << std::endl << "***PrintLimitExceeded***" << std::endl;
            return stream;
        }
    }
    stream << std::endl;
    return stream;
}

template <class T>
std::ostream& operator<<(std::ostream& stream, const FCFSList<T*>& l)
{
    static const int MAX_PRINT = 100;

    if(l.head->next == NULL) stream << "Empty";
    //
    int printLimit = 0;
    for(const FCFSNode<T*>* n = l.head->next; n != NULL; n = n->next)
    {
        stream << (*n->item);
        if(n->next != NULL) stream << " -> ";
        //
        printLimit++;
        if(printLimit == MAX_PRINT)
        {
            stream << std::endl << "***PrintLimitExceeded***" << std::endl;
            return stream;
        }
    }
    stream << std::endl;
    return stream;
}

template<class T>
std::ostream& operator<<(std::ostream& stream, const SortedList<T>& l)
{
    static const int MAX_PRINT = 100;

    stream << "Front to Back" << std::endl;
    if(l.head == NULL)
    {
        stream << "Empty" << std::endl;
    }
    else
    {
        int printLimit = 0;
        for(const SortedListNode<T>* n = l.head; n != NULL; n = n->next)
        {
            stream << *n->item;
            if(n->next != NULL) stream << " <-> ";
            //
            printLimit++;
            if(printLimit == MAX_PRINT)
            {
                stream << std::endl << "***PrintLimitExceeded***" << std::endl;
                return stream;
            }
        }
        stream << std::endl;
    }
    stream << "Back to Front" << std::endl;
    if(l.back == NULL)
    {
        stream << "Empty" << std::endl;
    }
    else
    {
        int printLimit = 0;
        for(const SortedListNode<T>* n = l.back; n != NULL; n = n->prev)
        {
            stream << *n->item;
            //
            if(n->prev != NULL) stream << " <-> ";
        }
        stream << std::endl;
        //
        printLimit++;
        if(printLimit == MAX_PRINT)
        {
            stream << std::endl << "***PrintLimitExceeded***" << std::endl;
            return stream;
        }
    }
    return stream;
}

std::ostream& operator<<(std::ostream& stream, const Hospital& h)
{
    stream << "***Reg Queue***" << std::endl;
    stream << h.regQueue << std::endl;

    stream << "***Exam Queue***" << std::endl;
    stream << h.examQueue << std::endl;

    stream << "***Events***" << std::endl;
    stream << h.eventQueue << std::endl;

    stream << "***Patients under Exam***" << std::endl;
    if(h.patientsInExam[0])
        stream << *(h.patientsInExam[0]) << std::endl;
    else
        stream << "Empty" << std::endl;
    stream << "--\n";
    if(h.patientsInExam[1])
        stream << *(h.patientsInExam[1]) << std::endl;
    else
        stream << "Empty" << std::endl;
    stream << "--";
    stream << std::endl;
    return stream;
}

// ========================= //
//           MAIN            //
// ========================= //
#include <iostream>
#include "Hospital.h"

void printTestHeader(const std::string& testName) {
    std::cout << "\n=== " << testName << " ===\n";
    std::cout << "----------------------------------------\n";
}

void testBasicRegistration() {
    printTestHeader("Basic Registration Test");
    
    // Create hospital with different examination times for doctors
    Doctor d0(1); // doctor with baseline time 1
    Doctor d1(3); // doctor with baseline time 3
    Hospital hospital(d0, d1, 4, 3); // registrationTime=4, doctorCheckTime=3
    
    std::cout << "Initial state:\n" << hospital << "\n";
    
    // Add a single patient
    std::cout << "Adding Patient(1, 2)\n";
    hospital.AddPatient(1, 2);
    std::cout << "After adding patient:\n" << hospital << "\n";
    
    // Process events
    for(int i = 0; i < 5; i++) {
        std::cout << "\nIteration " << i << ":\n";
        EventResult result = hospital.DoSingleEventIteration();
        std::cout << result << "\n";
        std::cout << "Hospital state:\n" << hospital << "\n";
    }
}

void testMultiplePatients() {
    printTestHeader("Multiple Patients Test");
    
    Doctor d0(1);
    Doctor d1(3);
    Hospital hospital(d0, d1, 4, 3);
    
    // Add multiple patients with different priorities
    hospital.AddPatient(1, 2);  // higher priority
    hospital.AddPatient(2, 21); // lower priority
    hospital.AddPatient(3, 1);  // highest priority
    
    std::cout << "After adding all patients:\n" << hospital << "\n";
    
    // Process events
    for(int i = 0; i < 10; i++) {
        std::cout << "\nIteration " << i << ":\n";
        EventResult result = hospital.DoSingleEventIteration();
        std::cout << result << "\n";
        std::cout << "Hospital state:\n" << hospital << "\n";
    }
}

void testDoctorBehavior() {
    printTestHeader("Doctor Behavior Test");
    
    Doctor d0(2);
    Doctor d1(4);
    Hospital hospital(d0, d1, 3, 2);
    
    // Add patients to test doctor examination timing
    hospital.AddPatient(1, 0);  // highest priority, will take longest
    hospital.AddPatient(2, 10); // medium priority
    hospital.AddPatient(3, 20); // lowest priority, will take shortest time
    
    std::cout << "After adding all patients:\n" << hospital << "\n";
    
    // Process enough events to see complete examination cycle
    for(int i = 0; i < 15; i++) {
        std::cout << "\nIteration " << i << ":\n";
        EventResult result = hospital.DoSingleEventIteration();
        std::cout << result << "\n";
        std::cout << "Hospital state:\n" << hospital << "\n";
    }
}

void testQueuePriority() {
    printTestHeader("Queue Priority Test");
    
    Doctor d0(1);
    Doctor d1(2);
    Hospital hospital(d0, d1, 2, 2);
    
    // Add patients in non-priority order to test sorting
    hospital.AddPatient(1, 15); // lower priority
    hospital.AddPatient(2, 5);  // higher priority
    hospital.AddPatient(3, 10); // medium priority
    
    std::cout << "After adding all patients:\n" << hospital << "\n";
    
    // Process events to see priority handling
    for(int i = 0; i < 10; i++) {
        std::cout << "\nIteration " << i << ":\n";
        EventResult result = hospital.DoSingleEventIteration();
        std::cout << result << "\n";
        std::cout << "Hospital state:\n" << hospital << "\n";
    }
}

int main() {
    try {
        testBasicRegistration();
        testMultiplePatients();
        testDoctorBehavior();
        testQueuePriority();
        
        std::cout << "\nAll tests completed.\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
