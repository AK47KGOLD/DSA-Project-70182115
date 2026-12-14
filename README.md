
## Database Setup

1. Install MySQL Server 8.0.
2. Open MySQL Workbench.
3. Connect to your MySQL Server.
4. Open `database/voting_system.sql`.
5. Execute the SQL script to create the database and its tables.
6. Ensure the database name is `online_voting_system`.

## Database Configuration

The application retrieves the MySQL password from an environment variable instead of storing it directly in the source code.

**Database Connection Details:**

| Setting | Value |
|---|---|
| Host | 127.0.0.1 |
| Port | 3306 |
| Username | root (or your MySQL username) |
| Password | `MYSQL_PASSWORD` environment variable |
| Database | online_voting_system |

### Set MySQL Password in PowerShell

Run this command before launching the application:

```powershell
$env:MYSQL_PASSWORD = Read-Host "Enter MySQL password"
```

### Set MySQL Password in Command Prompt (CMD)

```cmd
set "MYSQL_PASSWORD=YOUR_MYSQL_PASSWORD"
```

Run the application from the same terminal session in which the environment variable was configured.

**Security Note:** Never hardcode or publish actual database passwords or private credentials.
