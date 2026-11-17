# WorkNest

#### Name: John Manuel Domalaon
#### GitHub Username: sevi-devx
#### Location: Sorsogon City, Philippines
#### Video URL: https://www.youtube.com/watch?v=6M37DWZtYxI

#### Description:

**WorkNest** is a full-stack employee management dashboard built to streamline workforce administration and human resources operations. Designed with a clean, modern, and responsive user interface, WorkNest provides business owners, human resource professionals, and team leads with a centralized web platform to efficiently oversee employee records in real time. The goal of WorkNest is to eliminate complex, error-prone manual spreadsheets by organizing workforce data inside a structured, secure web dashboard.

> **Development Status Note:** WorkNest is currently under active development. The core CRUD (Create, Read, Update, Delete) operations for employee records are fully implemented, functional, and integrated with the backend database. Additional administrative modules—such as department filtering, attendance tracking, and role-based permissions—are planned for future updates.

---

### Why WorkNest Was Built

Managing workforce data efficiently is one of the most critical challenges facing small to medium-sized organizations. As teams grow, keeping track of employee information via static files or spreadsheets leads to data inconsistency, lack of centralized access, and difficulty making updates. WorkNest was created as a modern web solution to simplify employee record-keeping. By hosting employee records on a centralized web application backed by a dedicated server and database, administrators can create, retrieve, modify, and purge employee entries seamlessly from any modern web browser.

---

### Core Functionality & Features

1. **Centralized Employee Dashboard:**
   The landing view of the application serves as an intuitive administrative control panel. It renders a clean, organized tabular view displaying all currently registered employees in the system. Each entry clearly presents vital worker details, including full name, job title, email address, phone number, department assignment, and active employment status.

2. **Add New Employee (Create):**
   Administrators can easily onboard new team members using a dedicated "Add Employee" form route. The frontend form validates user input before sending a POST request to the server, ensuring required fields (such as name and email) are provided before writing new records to the database. Upon successful submission, the system routes the user back to the dashboard with the newly created employee record reflected instantly.

3. **Edit Employee Profiles (Update):**
   Employee positions, contact details, and departments frequently change over time. WorkNest features an "Edit Employee" module that populates a pre-filled update form with existing records fetched from the database. Once modified by the administrator, an HTTP submission updates the database record and re-renders the updated details on the main dashboard without data corruption.

4. **Delete Employee Records (Delete):**
   To maintain accurate and up-to-date staff rosters, managers can delete outdated or terminated employee records. Clicking the action button triggers a server request that executes a deletion query against the database, removing the record and refreshing the main view immediately.

---

### Technical Architecture & Code Structure

WorkNest is structured following industry-standard model-view-controller patterns and JavaScript web application design:

- `server.js`: The backend application entry point configured using Node.js and the Express web framework. It defines API endpoints and page routes, configures middleware for parsing request bodies (JSON and URL-encoded data), manages database connections, and serves static frontend assets.
- `public/`: Houses client-facing static assets, including CSS stylesheets for dashboard styling, frontend JavaScript files for client-side interactivity, and HTML templates rendered to users.
- `routes/` (or Controller modules): Encapsulates application routing logic, separating HTTP handlers for adding, editing, and deleting records from core server configuration.
- `package.json`: Manages the Node.js project environment, listing necessary dependencies (such as Express) alongside startup scripts for starting the local web server.
- `README.md`: Provides comprehensive documentation covering project installation, execution steps, architectural decisions, and final submission metadata.

---

### How to Run the Project Locally

To run WorkNest locally on your machine, ensure you have **Node.js** and **npm** installed, then follow these steps:

1. Clone or download the project folder and open your terminal inside the project directory:
   ```bash
   cd worknest
