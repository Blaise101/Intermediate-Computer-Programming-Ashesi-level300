-- Run this script as a MySQL administrator after creating the uarms database.
-- Change the password here and in VisualStudioProject/UARMS/config/appsettings.ini.
CREATE USER IF NOT EXISTS 'uarms_app'@'localhost' IDENTIFIED BY 'ChangeThisPassword!2026';
CREATE USER IF NOT EXISTS 'uarms_app'@'127.0.0.1' IDENTIFIED BY 'ChangeThisPassword!2026';
ALTER USER 'uarms_app'@'localhost' IDENTIFIED BY 'ChangeThisPassword!2026';
ALTER USER 'uarms_app'@'127.0.0.1' IDENTIFIED BY 'ChangeThisPassword!2026';
GRANT SELECT, INSERT, UPDATE, DELETE ON uarms.* TO 'uarms_app'@'localhost';
GRANT SELECT, INSERT, UPDATE, DELETE ON uarms.* TO 'uarms_app'@'127.0.0.1';
FLUSH PRIVILEGES;
