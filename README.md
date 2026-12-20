# 🚦 CivicFlow
### Priority-Aware Community Repair & Resource Dispatch System

![C++](https://img.shields.io/badge/Language-C%2B%2B-blue)
![DSA](https://img.shields.io/badge/Concepts-Data%20Structures%20%26%20Algorithms-orange)
![Project](https://img.shields.io/badge/Type-Semester%20Project-green)
![Status](https://img.shields.io/badge/Status-Academic%20Prototype-purple)

## 📌 Overview

**CivicFlow** is a C++ console-based application designed to improve the management of community repair complaints and resource dispatching.

The system registers public complaints, calculates their priority scores, and uses a **Binary Max Heap** to ensure that the most urgent issues are handled first.

It also manages repair teams, tracks complaint progress, supports searching, and generates reports.

This project demonstrates how fundamental **Data Structures and Algorithms (DSA)** can be applied to solve real-world community service challenges.

## ❗ Problem Statement

Traditional complaint management systems may face challenges such as:

- Delayed response to urgent community problems
- Processing complaints in arrival order instead of urgency
- Inefficient repair team allocation
- Difficulty tracking complaint progress
- Lack of organized complaint records and reporting

CivicFlow provides a structured, priority-based approach to handling these issues.

## 🎯 Project Objectives

- Register and manage community repair complaints
- Calculate complaint priority automatically
- Process high-priority issues before less urgent ones
- Manage repair teams and their availability
- Track complaint status from registration to completion
- Search complaint records by ID
- Generate a text-based report

## ✨ Key Features

- 📝 Complaint Registration
- ⚖️ Automatic Priority Calculation
- 🌲 Manually Implemented Binary Max Heap
- 🚧 Repair Team Management
- 🚑 Priority-Based Complaint Dispatch
- 🔄 Complaint Status Tracking
- 🔍 Complaint Search by ID
- 📄 Report Generation Using File Handling
- 💻 Simple Console Interface

## 🧮 Priority Calculation

CivicFlow calculates the priority score using the following formula:

```text
Priority = (Severity × 20) + (Affected Level × 10) + (Emergency × 30)
```

### Parameters

| Parameter | Range | Description |
|---|---|---|
| Severity | 1–5 | Seriousness of the issue |
| Affected Level | 1–5 | Level of population affected |
| Emergency | 0 or 1 | Whether the issue is an emergency |

**Example:**

Severity = 5  
Affected Level = 4  
Emergency = 1

```text
Priority = (5 × 20) + (4 × 10) + (1 × 30)
Priority = 100 + 40 + 30
Priority = 170
```

A higher score represents a higher-priority complaint.

## 🛠️ Technologies Used

- C++
- Data Structures and Algorithms
- Structures and Arrays
- Binary Max Heap
- Linear Searching
- File Handling (`fstream`)
- Console-Based User Interface

## 📚 DSA Concepts Implemented

| Concept | Application |
|---|---|
| Binary Max Heap | Prioritizing complaints |
| Arrays | Storing complaints and teams |
| Structures | Organizing complaint and team data |
| Linear Search | Searching complaints by ID |
| File Handling | Generating system reports |
| Heapify | Maintaining heap order after dispatch |

The project uses manually implemented data structures and avoids STL containers such as `vector` and `priority_queue` to demonstrate core DSA concepts.

## 🔄 System Workflow

1. Register a community repair complaint.
2. Enter issue details, severity, affected population, and emergency status.
3. Calculate the priority score.
4. Insert the complaint into the Binary Max Heap.
5. Select the highest-priority complaint for dispatch.
6. Assign an available repair team.
7. Update the complaint status after completion.
8. Generate reports or search existing records.

## ⏱️ Time Complexity

| Operation | Complexity |
|---|---|
| Insert Complaint into Heap | O(log n) |
| Dispatch Highest Priority | O(log n) |
| Search Complaint | O(n) |
| Display All Complaints | O(n) |
| Find Available Team | O(t) |

Where `n` represents complaints and `t` represents repair teams.

## 🚀 Future Enhancements

- GUI or web-based dashboard
- Permanent database storage
- GPS-based complaint locations
- Map visualization and route optimization
- Specialty-based repair team allocation
- User authentication and role management
- Real-time complaint notifications
- Advanced reporting and analytics

## 🎓 Academic Project

CivicFlow is developed as a **C++ Data Structures and Algorithms semester project** to demonstrate the practical application of DSA in community problem-solving.

## 👨‍💻 Contributors

Add your project team members here:

- Your Name — Developer
- Team Member 2
- Team Member 3

## 📜 License

This project is intended for educational purposes. A license can be added if you plan to distribute or reuse the code publicly.

---

**CivicFlow — Smarter Dispatch. Stronger Community.**
