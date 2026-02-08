CREATE TABLE Users (
    id INT PRIMARY KEY AUTO_INCREMENT,
    role ENUM('student', 'teacher', 'admin'),
    name VARCHAR(100),
    email VARCHAR(100) UNIQUE,
    password VARCHAR(255)
);

CREATE TABLE Students (
    reg_no VARCHAR(20) PRIMARY KEY,
    user_id INT,
    branch ENUM('ECE', 'CSE', 'EEE', 'CIVIL', 'MECH', 'DS', 'AIML'),
    semester INT,
    FOREIGN KEY (user_id) REFERENCES Users(id)
);

CREATE TABLE Teachers (
    teacher_id INT PRIMARY KEY AUTO_INCREMENT,
    user_id INT,
    branch VARCHAR(10),
    qualification VARCHAR(50),
    FOREIGN KEY (user_id) REFERENCES Users(id)
);

CREATE TABLE Attendance (
    id INT PRIMARY KEY AUTO_INCREMENT,
    student_reg_no VARCHAR(20),
    teacher_id INT,
    date DATE,
    status ENUM('Present', 'Absent'),
    FOREIGN KEY (student_reg_no) REFERENCES Students(reg_no)
);
<div class="container">
    <h2>Mark Class Attendance</h2>
    <p id="status"></p>
    <button onclick="verifyLocation()" class="btn btn-primary">Check-in at College</button>
    
    <div id="attendance-list" style="display:none;">
        </div>
</div>

<script>
function verifyLocation() {
    const COLLEGE_LAT = 17.1189; // Replace with Sree Vahini exact Lat
    const COLLEGE_LON = 80.6083; // Replace with Sree Vahini exact Lon
    
    if (navigator.geolocation) {
        navigator.geolocation.getCurrentPosition((pos) => {
            const dist = getDistance(pos.coords.latitude, pos.coords.longitude, COLLEGE_LAT, COLLEGE_LON);
            if (dist < 0.5) { // 500 meters range
                document.getElementById('attendance-list').style.display = 'block';
                document.getElementById('status').innerText = "Location Verified: Welcome to Campus.";
            } else {
                alert("You are not within college premises!");
            }
        });
    }
}

function getDistance(lat1, lon1, lat2, lon2) {
    // Haversine formula to calculate distance in KM
    const R = 6371; 
    const dLat = (lat2-lat1) * Math.PI / 180;
    const dLon = (lon2-lon1) * Math.PI / 180;
    const a = Math.sin(dLat/2) * Math.sin(dLat/2) +
            Math.cos(lat1 * Math.PI / 180) * Math.cos(lat2 * Math.PI / 180) * Math.sin(dLon/2) * Math.sin(dLon/2);
    return R * 2 * Math.atan2(Math.sqrt(a), Math.sqrt(1-a));
}
</script>
from flask import Flask, request, jsonify
from flask_mail import Mail, Message
from fpdf import FPDF
import sqlite3

app = Flask(__name__)

# Email Config
app.config['MAIL_SERVER']='smtp.gmail.com'
app.config['MAIL_PORT'] = 465
app.config['MAIL_USERNAME'] = 'your-college-email@gmail.com'
app.config['MAIL_USE_SSL'] = True
mail = Mail(app)

# Export PDF Function
@app.route('/export_report/<reg_no>')
def export_pdf(reg_no):
    pdf = FPDF()
    pdf.add_page()
    pdf.set_font("Arial", size=12)
    pdf.cell(200, 10, txt=f"Attendance Report for {reg_no}", ln=True, align='C')
    
    # Fetch data from SQL and loop through it
    # pdf.cell(200, 10, txt=f"Date: 2024-05-20 | Status: Present", ln=True)
    
    pdf.output(f"{reg_no}_report.pdf")
    return "PDF Generated"

# Low Attendance Alert
def check_low_attendance():
    # Logic: If attendance < 75%, trigger mail
    msg = Message("Low Attendance Alert",
                  sender="admin@sreevahini.edu.in",
                  recipients=["student@email.com"])
    msg.body = "Your attendance is below 75%. Please meet your HOD."
    mail.send(msg)

if __name__ == '__main__':
    app.run(debug=True)
