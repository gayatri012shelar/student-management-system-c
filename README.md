# 🎓 Student Management System (C)

A command-line Student Management System written in **C**, designed to manage school students’ academic records for **Standards 8–10** and **Divisions A–J**.  
The system stores data in a **CSV file** (`students.csv`) for easy portability and future data analysis.

---

## 🧩 Features

- 📋 **Add New Students**
  - Automatically enforces class capacity limits (30 students per class/division)
  - Prevents duplicate active records for the same Standard, Division, and Roll

- 🧾 **Display Data**
  - View all records in raw CSV format
  - View students filtered by **Standard** and **Division**

- 🔍 **Search Functionality**
  - Find a student using **Standard + Division + Roll number**

- ❌ **Soft Delete**
  - Marks a student as inactive without deleting their data from the CSV
  - Frees up capacity for new students

- 📊 **Capacity Statistics**
  - Shows real-time capacity usage for each class (Std 8–10, Div A–J)

- 🕒 **Automatic Timestamping**
  - Each record is stored with a creation timestamp

---

## 🧮 Subjects & Marks Breakdown

Each student’s grand total is calculated out of **600 marks**, divided as follows:

| Subject              | Max Marks | Notes |
|----------------------|------------|--------|
| English              | 100        |  |
| Marathi              | 100        |  |
| Maths 1              | 50         | Paper 1 |
| Maths 2              | 50         | Paper 2 |
| Science 1            | 50         | Paper 1 |
| Science 2            | 50         | Paper 2 |
| History + Political Science | 60 | Combined total |
| Geography            | 40         |  |
| Third Language       | 100        | Based on division |

### Third Language Scheme

| Division | Scheme Type | Details |
|-----------|--------------|----------|
| A–D | Full Hindi | 100 marks |
| E–F | Half Hindi + Half German | 50 + 50 |
| G–H | Half Hindi + Half French | 50 + 50 |
| I–J | Full Sanskrit | 100 marks |

---

## 📁 File Structure
```
student-management-system-c/
│
├── sms.c # Main C source code (contains all program logic)
└── README.md # Documentation (project overview, usage, and instructions)
```
---

## ⚙️ How to Compile & Run

### 🧱 Compile
```bash
gcc -o sms sms.c
```
---

### ▶️ Run
```bash
sms.exe
```
---

## 📜 Menu Options
```mathematica
Menu:
 1) Add Student
 2) Display All (raw CSV style)
 3) Display by Class (Std & Div)
 4) Search Student (Std, Div, Roll)
 5) Delete Student (soft delete)
 6) Capacity Stats
 7) Exit
```
---

## 💾 Data Storage Format
All data is stored in students.csv with the following header:
```pgsql
Timestamp,Standard,Division,Roll,Name,English,Marathi,Maths1,Maths2,Science1,Science2,HistoryPol,Geography,TLScheme,TL_Hindi,TL_German,TL_French,TL_Sanskrit,TL_Total,GrandTotal,Percentage,Active
```

### Example Record:
```less
2025-10-21 19:30:05,9,B,12,John Doe,87,90,45,48,46,50,60,40,FULL_HINDI,92,0,0,0,92,608,101.33,1
```

## 🧠 Implementation Details
- Uses CSV file I/O for persistent data storage
- Validates input ranges for all marks
- Computes grand total and percentage automatically
- Supports soft deletion (marks record inactive instead of removing)
- Automatically generates CSV header if missing
- Tracks active and deleted students separately
---

## 🧑‍💻 Technologies Used
- **Language:** C
- **Libraries:** ```stdio.h```, ```stdlib.h```, ```string.h```, ```ctype.h```, ```time.h```
- **Data Format:** CSV (Comma-Separated Values)
---

## 🚀 Future Enhancements
- Edit or update student details
- Generate individual report cards
- Export filtered data by class or division
- Add teacher/admin authentication
---

## 🏁 Author
- **Gayatri Shelar**
- B.Sc. Information Technology (2022-2026) — Narsee Monjee College of Commerce and Economics, Mumbai
---