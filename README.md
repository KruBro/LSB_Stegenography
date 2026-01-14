# 🕵️ LSB Steganography in C

> **"The Art of Invisible Data"** — Hide secret text messages inside standard BMP images without anyone noticing.

---

## 📖 Table of Contents

- [About the Project](#about-the-project)
- [How It Works](#how-it-works)
- [Project Structure](#project-structure)
- [Getting Started](#getting-started)
- [Usage](#usage)
- [Encoding (Hiding Data)](#1-encoding-hiding-data)
- [Decoding (Extracting Data)](#2-decoding-extracting-data)
- [Technical Details](#technical-details)

---

## 📝 About the Project

This application is a command-line tool written in **C** that implements **Least Significant Bit (LSB) Steganography**. It allows you to:

1. **Embed** a secret text file into a `.bmp` image.
2. **Extract** the hidden text from the image later.

The resulting **stego-image** looks identical to the original to the naked eye, making it an effective way to transport hidden data without detection.

---

## ⚙️ How It Works

Steganography hides data by modifying the bits of the image that contribute the *least* to its visual appearance: the **Least Significant Bits (LSB)**.

### Core Idea

1. **Image Data**: Each pixel is stored as bytes (RGB).
2. **Secret Data**: One bit of secret data is taken at a time.
3. **Embedding**: That bit replaces the LSB of an image byte.
4. **Result**: The image byte changes by at most ±1 — visually imperceptible.

---

## 📂 Project Structure

```bash
.
├── main.c          # Entry point (argument parsing)
├── common.h        # Global constants (magic string)
├── types.h         # Custom data types (Status, uint)
├── Encoding
│   ├── encode.c   # Encoding logic implementation
│   └── encode.h   # Encoding structures & prototypes
├── Decoding
│   ├── decode.c   # Decoding logic implementation
│   └── decode.h   # Decoding structures & prototypes
└── README.md       # Documentation
