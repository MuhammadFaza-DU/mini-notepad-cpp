# Mini Notepad C++

🚀 CLI-based text editor built in C++ implementing Linked List and Stack (Undo/Redo system)

---

## 📌 Overview

Mini Notepad adalah aplikasi text editor sederhana berbasis CLI yang dibuat untuk mensimulasikan cara kerja editor teks dengan fitur undo/redo dan multi-tab.

Project ini menekankan implementasi struktur data dalam kasus nyata.

---

## 🧠 Key Concepts

* Linked List → penyimpanan baris teks
* Stack → undo & redo system
* Dynamic memory management

---


---

## ✨ Features

* Insert baris pada posisi tertentu
* Delete baris
* Undo & Redo (menggunakan Stack)
* Multi-tab editing
* History aktivitas pengguna

---

## 🧠 Data Structures Used

* **Linked List**

  * Digunakan untuk menyimpan baris teks secara dinamis
* **Stack**

  * Digunakan untuk implementasi Undo dan Redo

---

## ⚙️ How It Works

Setiap aksi user (insert/delete) disimpan dalam bentuk **Action**:

* Disimpan ke stack (undo)
* Dipindahkan ke redo saat undo dilakukan
* Menggunakan pendekatan LIFO (Last In First Out)

---

## 🖥️ How to Run

### Compile:

```bash
g++ src/main.cpp -o notepad
```

### Run:

```bash
notepad
```

---

## 📁 Project Structure

```
mini-notepad-cpp/
│
├── src/
│   └── main.cpp
├── README.md
├── .gitignore
```

---

## 🚀 Purpose

Project ini dibuat untuk:

* Memperdalam pemahaman struktur data
* Membangun portfolio di bidang software engineering
* Melatih logika undo/redo system

---

## ⚠️ Limitations

* Belum mendukung penyimpanan ke file
* Masih berbasis CLI (belum GUI)
* Semua logic masih dalam satu file

---

## 🔧 Future Improvements

* Tambah fitur save/load file
* Refactor ke multi-file (modular)
* Tambah fitur search text
* Implementasi GUI (Qt / ImGui)

---

## 👤 Author

MuhammadFaza-DU
