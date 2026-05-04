# Mini Notepad C++

🚀 CLI-based text editor built in C++ with undo/redo and multi-tab support

## 📌 Overview

Mini Notepad adalah aplikasi text editor sederhana berbasis Command Line Interface (CLI) yang dibangun menggunakan C++.
Project ini berfokus pada implementasi struktur data untuk menangani manipulasi teks secara dinamis.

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
