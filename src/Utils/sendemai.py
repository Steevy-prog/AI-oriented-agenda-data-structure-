import smtplib
from email.message import EmailMessage
import sys

def main():
    if len(sys.argv) < 3:
        print("❌ Usage: python send_mail.py <subject> <body>")
        return

    subject = sys.argv[1]
    body = sys.argv[2]

    # Replace with your email and app password (not your Gmail password)
    sender_email = "alarmerobot@gmail.com"
    sender_password = "mmktunzfumlpkiap"  # Use Gmail App Passwords
    receiver_email = "youmtomarion98@gmail.com"

    msg = EmailMessage()
    msg.set_content(body)
    msg["Subject"] = subject
    msg["From"] = sender_email
    msg["To"] = receiver_email

    try:
        with smtplib.SMTP_SSL("smtp.gmail.com", 465) as smtp:
            smtp.login(sender_email, sender_password)
            smtp.send_message(msg)
          
    except Exception as e:
        print(f"❌ Failed to send email: {e}")

if __name__ == "__main__":
    main()
