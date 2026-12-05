# Assumptions, limitations and configurable rules

## Forms not included in the assignment attachment

The CS313 project brief refers to a Student Admission Application form and an Academic Staff Application form. The supplied PDF contains the requirement to use these forms but does not include either form. This project therefore uses a practical starter set of common attributes:

- **Person:** first name, last name, other names, email, phone, gender, date of birth and address.
- **Student:** student number, programme, admission date, entry year and status.
- **Faculty:** employee number, department, academic title, hire date and status.
- **Admin Staff:** employee number, optional department, job title, hire date and status.

These attributes must be checked and updated if the actual Ashesi application forms are supplied. Do not represent them as an exact transcription of an official form.

## Academic rules that require institutional confirmation

The assignment requires GPA and class-of-degree reporting but does not state the official grading scale, credit threshold or award classification boundaries. The seed database therefore contains demonstration values only:

- Grade-point mapping used by grade entry: A=4.0, A-=3.7, B+=3.3, B=3.0, B-=2.7, C+=2.3, C=2.0, C-=1.7, D+=1.3, D=1.0 and F=0.0.
- Demo programme graduation credit requirement: 120 credits.
- Demo class minima: Pass 1.00, Third Class 2.00, Second Class Lower 2.50, Second Class Upper 3.00 and First Class 3.60.

These defaults illustrate configurability only. Update them with the approved academic policy before any official transcript, GPA or graduation decision is made. The SQL table `graduation_classifications` and field `programmes.required_credits` are editable by administrators.

## Technical assumptions

- Database target: XAMPP MariaDB (or MySQL 8.0+) with InnoDB.
- Desktop target: Windows 10/11 x64, Visual Studio 2022, MSVC v143, C++/CLI and .NET Framework 4.8.
- Database connectivity: 64-bit MySQL Connector/ODBC Unicode driver through `System.Data.Odbc`.
- The application expects one currently active Semester when students register.
- Each person has one login; login roles are Admin, Faculty and Student.
- Password hashing uses PBKDF2-HMAC-SHA1 (150,000 iterations, 32-byte derived output) for .NET Framework 4.8 compatibility in this starter project. A production system should use an institution-approved modern identity provider or a current password-hashing scheme with managed credential migration.

## Not included / production gaps

- Exact admission and staff application form fields cannot be verified without the actual forms.
- No password self-service reset, MFA, SSO, email notifications, payment gateway or document upload workflow.
- No live deployment, network threat modelling, penetration test or 10,000-student load test has been performed.
- No role-specific audit report UI is provided, although the database includes an audit log table.
- The app is a course-project prototype and must undergo review before real student records are stored.
