# Day 23 - #100DaysOfCode
# Quick revision script covering OOP, Exception Handling, and File I/O

class StudentRecord:
    def __init__(self, name, enrollment_no, marks):
        self.name = name
        self.enrollment_no = enrollment_no
        self.marks = marks

    def calculate_percentage(self):
        if not self.marks:
            raise ValueError("Marks list cannot be empty.")
        return sum(self.marks) / len(self.marks)

    def save_to_file(self, filename="student_report.txt"):
        try:
            with open(filename, "w") as file:
                file.write(f"Name: {self.name}\n")
                file.write(f"Enrollment: {self.enrollment_no}\n")
                file.write(f"Average: {self.calculate_percentage():.2f}%\n")
            print("Record saved successfully.")
        except (IOError, ValueError) as e:
            print(f"Error occurred: {e}")

if __name__ == "__main__":
    s1 = StudentRecord("Vishva", "25BT04200", [82, 76, 88, 91])
    s1.save_to_file()