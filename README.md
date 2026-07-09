# Console-Based Social Network Application

## Project Overview

This project is a **console-based Social Network Application** developed in **C++** using the principles of **Object-Oriented Programming (OOP)**. The application simulates the core functionality of a social media platform, allowing users to interact with friends, pages, posts, comments, and memories through a command-line interface.

The project emphasizes clean OOP design, dynamic memory management, and efficient data organization without using global variables. All data structures are dynamically allocated, and memory is properly deallocated to prevent memory leaks.

## Features

### User Management

* Login by User ID and set the current user.
* View a user's friend list.
* View pages liked by a user.

### Timeline and Pages

* Display a user's timeline.
* View any page and its complete timeline.
* Display individual posts along with their comments.

### Post Interactions

* Like posts.
* View the list of users/pages who liked a post.
* Add comments to existing posts.
* Create new posts with activities.
* Share memories from previous posts.

### Home Feed

* Display the current user's home feed.
* Show posts from the last two days shared by:

  * The current user
  * Friends
  * Liked pages

## Object-Oriented Design

The application is built around multiple interacting classes, including:

* **User**
* **Page**
* **Post**
* **Comment**
* **Activity** (for activity-based posts)
* **Memory** (for sharing old posts)

Each class encapsulates its own data and behavior while maintaining relationships with other classes through dynamic pointers.

## Technical Highlights

* Console-based user interface
* Fully object-oriented implementation
* Dynamic memory allocation throughout the project
* Double pointers used wherever arrays of objects are required
* No global variables or global functions
* Proper constructors, destructors, and memory cleanup
* Modular and reusable class design
* Supports timelines, pages, comments, likes, activities, and memories

## Learning Outcomes

This project demonstrates practical implementation of:

* Object-Oriented Programming (OOP)
* Classes and Objects
* Encapsulation
* Composition and Associations
* Dynamic Memory Allocation
* Pointer and Double Pointer Management
* Destructor-based Memory Deallocation
* Modular Software Design
* Console Application Development

## Technologies Used

* **Language:** C++
* **Concepts:** Object-Oriented Programming (OOP), Dynamic Memory Management
* **Environment:** Console Application

## Project Purpose

The primary objective of this project is to simulate the basic functionality of a social networking platform while applying advanced C++ programming concepts. It serves as an academic project focused on strengthening object-oriented design, dynamic memory management, and software engineering best practices.
