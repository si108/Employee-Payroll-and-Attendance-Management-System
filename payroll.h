#ifndef PAYROLL_H
#define PAYROLL_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EMPLOYEES   100
#define MAX_ATTENDANCE  (MAX_EMPLOYEES * 12)
#define NAME_LEN        50
#define DEPT_LEN        30
#define EMP_FILE        "employees.dat"
#define ATT_FILE        "attendance.dat"
#define PAYROLL_FILE    "payroll.dat"
#define PAYSLIP_FILE    "payslips.txt"

typedef union {
    char bankAccount[20];
    char upiId[40];
} PaymentDetails;

typedef struct {
    int            id;
    char           name[NAME_LEN];
    char           department[DEPT_LEN];
    double         basicSalary;
    int            paymentType;     /* 1 = bank, 2 = UPI */
    PaymentDetails payment;
} Employee;

typedef struct {
    int  empId;
    int  month;
    int  year;
    int  daysInMonth;
    char status[32];
} Attendance;

typedef struct {
    int    empId;
    int    month;
    int    year;
    double workingDays;
    double effectiveDays;
    double absentDays;
    double attendancePct;
    double basic;
    double hra;
    double da;
    double allowance;
    double gross;
    double lopDeduction;
    double pf;
    double tax;
    double totalDeductions;
    double netSalary;
} Salary;

/* shared data (defined in employee.c / attendance.c / salary.c) */
extern Employee   employees[MAX_EMPLOYEES];
extern Attendance attendanceRecords[MAX_ATTENDANCE];
extern int        employeeCount;
extern int        attendanceCount;

extern double HRA_PERCENT, DA_PERCENT, FIXED_ALLOWANCE;
extern double PF_PERCENT, TAX_THRESHOLD, TAX_PERCENT;

/* utils.c */
void   readLine(const char *prompt, char *buf, size_t size);
int    readInt(const char *prompt, int min, int max);
double readDouble(const char *prompt, double min);
int    daysIn(int month, int year);

/* employee.c */
void saveEmployees(void);
void loadEmployees(void);
int  findEmployee(int id);
void addEmployee(void);
void listEmployees(void);

/* attendance.c */
void   saveAttendance(void);
void   loadAttendance(void);
int    findAttendance(int empId, int month, int year);
void   recordAttendance(void);
double calculateAttendance(const Attendance *att, double *workingDays, double *effectiveDays);

/* salary.c */
void calculateSalary(const Employee *emp, const Attendance *att, Salary *sal);
void appendPayroll(const Salary *sal);
void generatePayslip(const Employee *emp, const Salary *sal, FILE *out);
void payslipForEmployee(void);
void monthlyReport(void);

#endif
