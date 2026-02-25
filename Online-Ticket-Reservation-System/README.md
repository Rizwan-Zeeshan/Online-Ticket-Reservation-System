# Online Ticket Reservation System
It is an online ticket reservation console based application created in C++
MySQL is used for Database and Microsoft Visual Studio is used for development Process.

#How to setup MySQL in Visual Studio
1. Install MySQL Server (v 8.0) and MySQL Connector C++ (v 9.1)
2.	Configure Visual Studio:
•	Open your project in Visual Studio.
•	Right-click on your project in the Solution Explorer and select "Properties".
•	Go to C/C++ -> General -> Additional Include Directories and add the path to the MySQL Connector/C++ include directory as well as MySQL server include directory.
•	Go to Linker -> General -> Additional Library Directories and add the path to the MySQL Connector/C++ vs14 directory which you will find in lib64 directory as well as MySQL lib directory.
•	Go to Linker -> Input -> Additional Dependencies and add mysqlcppconn.lib and libmysql.lib.
•	Copy libmysql.dll file from MySQL Server include directory and paste it in your project directory where main.cpp file is.
•	Copy libcrypto-3-x64.dll and libssl-2-x64 files from MySQL Connector/C++ lib64 directory and paste it in your project directory where main.cpp file is.
•	#include <mysql.h> and run the code. If no problem occurs MySQL is set up correctly. 

#Tables in Database
run all queries in 'MySQL Queries.txt' file to create all required tables