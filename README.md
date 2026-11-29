# 🔎 ReClaim Hub: Lost & Found Management System (BUBT)

**ReClaim Hub** is a privacy-preserving, self-service C++ console application designed for **Bangladesh University of Business and Technology (BUBT)** students. It solves the common problems of informal social media lost-and-found posts and manual paper logs by integrating **six core data structures from scratch** (without STL containers) into an automated matching, verification, and handover workflow.

---

## ✨ Key Features

- **🔒 Blind Private Verification:** Sensitive item details (`Color`, `Brand`, `Extra Marks`, and `Zone`) are kept strictly `[private]` inside report nodes and hidden from public dashboards to prevent fake claims.
- **🎯 6-Point Automated Matching Engine:** Continuously evaluates every new report against all qualifying opposite-type reports in the same category:
  - **Mandatory:** Category, substring-similar Item Name, and exact Color (`+2` points)
  - **Optional Bonus:** Brand (`+1`) and Extra Marks (`+1`) — minimum `3` detail points required
  - **BUBT Campus Graph Proximity Bonus:** Same zone (`+2`) or directly connected building/floor (`+1`)
- **🤝 Two-Way Handover Confirmation:** Both the **Finder** (`Returned`) and **Owner** (`Received`) must independently confirm the physical exchange using their registered phone numbers before records are cleared.
- **🔄 Match Rejection & Automatic Re-Matching:** Either party can reject a false match, permanently preventing that pair from re-matching and automatically triggering a fresh search.
- **📋 Fair Per-Match Applicant Queue:** Each matched item includes a bounded FIFO waiting line (up to `3` applicants) so claimants receive the finder's contact details in strict arrival order.
- **📊 Lost Item Dashboard & Hotspot Analytics:** Displays active lost reports newest-first, an alphabetical (`A–Z`) directory of lost items, `O(log n)` keyword search, and BUBT's primary campus loss hotspot.
- **❌ Phone-Authenticated Report Cancellation:** Users can cancel any Lost or Found report using their Report ID and registered phone number.

---

## 🧠 Data Structures Used (Built from Scratch)

| # | Data Structure | Implementation in Code | Purpose |
| :-: | :--- | :--- | :--- |
| 1 | **1D Arrays** | `categories[6]`, `catExamples[6]`, `zones[9]`, `zoneLost[9]` | Fixed category indexing, BUBT zone mapping, and campus loss hotspot analytics |
| 2 | **2D Array of LIFO Stacks** | `stacks[2][6]` (`Report*`) | 12 independent stacks (6 categories × Lost/Found) with helper-stack middle deletion (`removeFromStack`) |
| 3 | **Singly Linked List** | `Match *matchHead` | Dynamic storage for all active matched items powering the Claim Section |
| 4 | **Bounded FIFO Queue** | `Application line[3]` inside each `Match` | Fair First-In, First-Out waiting line for up to 3 claimants per matched item |
| 5 | **Binary Search Tree (BST)** | `BST *root` | Case-insensitive `A–Z` lost item directory (`inorder`) and fast `O(log n)` keyword search (`searchBST`) |
| 6 | **Graph (Adjacency Matrix)** | `int graph[9][9]` | Models BUBT's 9 campus zones (Buildings 1–5, Library, Reading Room, Canteen, Admission Office) for proximity scoring |

---

## 🏫 BUBT Campus Zone Topology

The `9×9` adjacency matrix models BUBT's actual campus connectivity:
- **Building 1** ↔ Building 2, Admission Office (Ground Floor)
- **Building 2** ↔ Building 1, Building 3
- **Building 3** ↔ Building 2, Library (3rd Floor), Reading Room (4th Floor), Canteen (10th Floor)
- **Building 4 & Building 5** (Standalone buildings)
- **Internal B3 Floors:** Library (3F) ↔ Reading Room (4F) ↔ Canteen (10F)

---

## 📋 Main Menu Options

```text
=============================================
   ReClaim Hub: Lost & Found System (BUBT)
=============================================
 1) Found report
 2) Lost report
 3) Matched item dashboard
 4) Lost item dashboard
 5) Cancel a report
 6) Exit
```

---

## 🚀 Getting Started

### Prerequisites
- C++ Compiler (`g++` / MinGW-w64)
- Visual Studio Code or Code::Blocks (optional)

### Compile & Run
```bash
# Clone the repository
git clone [https://github.com/dabojitdas/ReClaim-Hub.git](https://github.com/dabojitdas/ReClaim-Hub.git)
cd ReClaim-Hub

# Compile the program
g++ main.cpp -o reclaim_hub

# Run on Windows
reclaim_hub.exe

# Run on Linux / macOS
./reclaim_hub
```

---

## 👥 Development Team (BUBT CSE — Intake 57, Section 3)

| Student ID | Name | Role | Assigned Modules & Data Structures |
| :--- | :--- | :--- | :--- |
| `20261103114` | **Srijon Rahman** | Team Leader | 1D Arrays (`categories`, `zones`, `zoneLost` Hotspot Analytics), Console Menu & Formatting, Input Helpers, Documentation |
| `20261103177` | **Sheikh Sadi Mohammad Shadhin** | Co-Leader | Per-Match Bounded FIFO Queue (`Application line[3]`), 9-Node BUBT Campus Zone Graph (`graph[9][9]` & Proximity Bonus) |
| `20261103254` | **Dabojit Das** | Stack Developer | 2D Array of LIFO Stacks (`stacks[2][6]`), Helper-Stack Deletion (`removeFromStack`), Report Cancellation & Two-Way Handover |
| `20261103102` | **Mohammad Shahriar Hossain** | System Architect & Algorithm Developer | System Integration, Singly Linked List (`matchHead`), 6-Point Matching & Re-Matching Engine (`tryMatch`), BST (`A–Z` Directory & Search) |

**Course Instructor:** Sumaiya Binte Shahid, Lecturer — Department of CSE, BUBT

---

## 🔮 Future Enhancements

- **Persistent Storage:** Save and load reports, matches, and analytics using `fstream` or SQLite.
- **Web & Mobile Portal:** Upgrade to a GUI/web platform with official BUBT Student ID authentication and blurred image previews.
- **Fuzzy Matching & Weighted Graph:** Add Levenshtein edit-distance tolerance for typos and BFS/Dijkstra shortest walking distances.
- **Auto-Archiving:** Archive unclaimed reports after 30 days and export campus-wide loss heatmaps.