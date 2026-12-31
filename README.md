Image Steganography Using LSB Technique
C Programming · File Handling · Bitwise Operations

## 📌 Project Overview

This project implements Image Steganography using the Least Significant Bit (LSB) technique in C programming. It allows users to hide secret information inside a BMP image without making noticeable changes to the original image.

The project supports both encoding and decoding operations. During encoding, secret file data is embedded into the least significant bits of the image pixel data. During decoding, the hidden information is extracted and restored into its original file format.

## 🎯 Objectives

- Understand and implement the LSB steganography technique.
- Hide confidential data inside BMP images.
- Extract hidden data from stego images.
- Practice file handling and bitwise operations in C.
- Implement modular programming using functions and structures.

## ⚙️ Technologies Used

- Programming Language: C
- Concepts: File Handling, Bitwise Operations, Structures, Pointers, Modular Programming
- Image Format: BMP
- Compiler: GCC

## 🔍 Working Principle

1. Encoding

- Accepts a source BMP image and a secret file.
- Checks whether the image has sufficient capacity.
- Copies the original BMP header.
- Embeds a magic string, secret file extension, file size, and secret data into the image using LSB manipulation.
- Generates a stego image named stego.bmp by default.

2. Decoding

- Accepts the stego BMP image.
- Extracts and verifies the magic string.
- Retrieves the secret file extension and file size.
- Extracts the hidden data from the image.
- Reconstructs the original secret file.

## 📂 Project Structure

text     Image-Steganography/     ├── main.c     ├── encode.c     ├── encode.h     ├── decode.c     ├── decode.h     ├── common.h     ├── types.h     ├── beautiful.bmp     ├── secret.txt     └── README.md     

## 🚀 How to Run

Step 1: Compile

bash     gcc main.c encode.c decode.c -o steganography     

Step 2: Encode secret data

bash     ./steganography -e beautiful.bmp secret.txt stego.bmp     

Step 3: Decode secret data

bash     ./steganography -d stego.bmp decoded     

The recovered file will be saved as decoded.txt.

## 💡 Key Concepts Implemented

- Least Significant Bit (LSB) manipulation
- Bitwise AND, OR and shift operations
- Binary file reading and writing
- BMP image header handling
- File size and image capacity calculation
- Modular programming in C
- Command-line argument validation

## 📚 Learning Outcomes

- Implementing data hiding techniques using C.
- Understanding how individual bits can be manipulated.
- Working with binary files and image data.
- Designing encoding and decoding modules.
- Developing a structured command-line application.
