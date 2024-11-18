// Server.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string.h>
#include "../Common/List.cpp"

typedef struct {
    char name[50];
    int index_number;
} Student;

void print_student(void* data) {
    Student* student = (Student*)data;
    std::cout << "Name: " << student->name << ", Index Number: " << student->index_number << "\n";
}

// Example of using List with Student struct
int main() {
    List student_list;
    initialize_list(&student_list, sizeof(Student));

    // Create some students
    Student student1 = { "Alice", 101 };
    Student student2 = { "Bob", 102 };
    Student student3 = { "Charlie", 103 };

    // Add students to the list
    push_back(&student_list, &student1);
    push_back(&student_list, &student2);
    push_front(&student_list, &student3);

    // Display the list of students
    std::cout << "Student List:\n";
    display_list(&student_list, print_student);

    // Access the first student
    Student* front_student = (Student*)front(&student_list);
    if (front_student) {
        std::cout << "\nFirst Student:\n";
        std::cout << "Name: " << front_student->name << ", Index Number: " << front_student->index_number << "\n";
    }

    // Access the last student
    Student* back_student = (Student*)back(&student_list);
    if (back_student) {
        std::cout << "\nLast Student:\n";
        std::cout << "Name: " << back_student->name << ", Index Number: " << back_student->index_number << "\n";
    }

    // Remove the first student
    std::cout << "\nRemoving first student...\n";
    pop_front(&student_list);

    // Display the list after removal
    std::cout << "\nUpdated Student List:\n";
    display_list(&student_list, print_student);

    // Clear the list
    clear_list(&student_list);
    std::cout << "\nCleared Student List\n";

    return 0;
}