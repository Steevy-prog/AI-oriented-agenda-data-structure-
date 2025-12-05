import smtplib
import sys
from email.mime.text import MIMEText
from email.mime.multipart import MIMEMultipart

# === Récupération des arguments depuis la ligne de commande ===
title, date, time, description = sys.argv[1:5]

# === Configuration de l'email ===
email_sender = "alarmerobot@gmail.com"
email_password = "mmkt unzf umlp kiap"
email_receivers = ["steevy.tongoue@2029.ucac-icam.com"]  # ➕ Ajoute ici d'autres mails si besoin

# === Sujet et contenus dynamiques ===
subject = f"📅 Rappel : {title}"

# Version texte brut
text_body = f"""
Bonjour,

Ceci est un rappel automatique pour l'événement suivant :

📝 Titre : {title}
📅 Date : {date}
⏰ Heure : {time}
🗒️ Description : {description}

Cordialement,
Votre Agenda Numérique
"""

# Version HTML
html_body = f"""
<html>
  <body>
    <p>Bonjour,</p>
    <p>Ceci est un rappel automatique pour l'événement suivant :</p>
    <ul>
      <li><strong>📝 Titre :</strong> {title}</li>
      <li><strong>📅 Date :</strong> {date}</li>
      <li><strong>⏰ Heure :</strong> {time}</li>
      <li><strong>🗒️ Description :</strong> {description}</li>
    </ul>
    <p>Cordialement,<br><strong>Votre Agenda Numérique</strong></p>
  </body>
</html>
"""

# === Construction du message ===
msg = MIMEMultipart("alternative")
msg["From"] = email_sender
msg["To"] = ", ".join(email_receivers)
msg["Subject"] = subject

msg.attach(MIMEText(text_body, "plain"))
msg.attach(MIMEText(html_body, "html"))

# === Envoi de l'email ===
try:
    server = smtplib.SMTP("smtp.gmail.com", 587)
    server.starttls()
    server.login(email_sender, email_password)
    server.sendmail(email_sender, email_receivers, msg.as_string())
    server.quit()
    print("✅ Email envoyé avec succès.")
except Exception as e:
    print("❌ Erreur lors de l'envoi :", e)