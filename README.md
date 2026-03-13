# queue-simulator-c
A queue simulation system built in C that models a single-server service environment using FIFO queues and stacks while tracking wait time, service time, and server performance statistics.
# Queue Simulator (C)

## Project Overview
This project implements a **Queue Simulator** using the C programming language as part of the **CSE207: Data Structures** course.

The simulator models a **single-server, single-queue system**, similar to service environments such as banks, supermarkets, and customer service centers.

The system tracks customer arrivals, service processes, and important performance statistics.

## Features
- FIFO Queue for customer management
- LIFO Stack for service history tracking
- Interactive simulation of customer arrivals and service
- Detailed statistics calculation
- Ability to reset simulation for multiple sessions

## Statistics Tracked
The simulator calculates:

- Average waiting time
- Average service time
- Maximum waiting time
- Maximum service time
- Server idle time
- Total number of customers served

These statistics help analyze the efficiency of the service system.

## Data Structures Used
- Queue (FIFO) – for managing customer arrivals
- Stack (LIFO) – for storing service history
- Structures – for storing customer data and simulation statistics

## Implementation
Programming Language: **C**

Main Components:
- `Customer` structure for storing customer information
- `Queue` for managing waiting customers
- `Stack` for recording service history
- `SimulationStats` for tracking system performance

## Real-World Application
Queue simulations are widely used in:

- Banking systems
- Supermarkets
- Hospitals
- Customer support centers
- Computer system scheduling

## Future Improvements
- Multi-server queue system
- Priority queue for VIP customers
- Graphical user interface
- Random customer generation
- Exporting results to CSV or PDF

## Team Members
- Sushmita Saha
- Rayhanul Islam
- Inzamam ul hoque
- **Esrat Jahan Jerin**

## Course Information
Course: **CSE207 – Data Structure**  
Instructor: **Md. Manowarul Islam**  
East West University
