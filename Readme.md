Login and Registration System (C++)

This is a simple Login and Registration System developed in C++ as part of the CodeAlpha Internship.

Features:
- User registration with username and password
- Duplicate username detection
- Input validation for username and password
- Password confirmation during registration
- Credentials stored in a file (users.txt)
- Basic password encoding for demonstration purposes
- Login verification system
- Menu-driven interface

How to Compile and Run:
g++ main.cpp -o login_system
./login_system

How It Works:
- User data is stored in a file named users.txt
- Each record is saved in the format: username:encoded_password
- Passwords are encoded using a simple character shift method

Note:
- users.txt is automatically created in the same directory
- Avoid manually editing the file to prevent errors
- This project uses simple encoding for learning purposes (not secure for real-world use)

Developed by: Areesha Matloob