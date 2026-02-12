# Gradebook Analyssis Tool 

Tool that reads a CSV file formatted as a 4 field comma separated list and prints useful statistics from this file. This project was made and inspired by a Data Structures and Algorithms class that I took a few semesters back.

## What does it do?
Given a CSV file formatted like the sample, it gives:
- general useful statistics: mean, median, minimum, maximum and count
- per assignment stats
- letter grade distribution for overall averages
- top n stduents by overall average (optional)

## Data Structures Used
- Vectors: for lists of data
- Unordered Maps: for identifying per student statistics
- Maps: for sorted output
- Sets: for unique assignment listing

# How to run
g++ -Wall gradebook.cpp

./a.out file.csv 

or

./a.out file.csv --top 2
