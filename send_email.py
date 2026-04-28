import smtplib
from email.mime.multipart import MIMEMultipart
from email.mime.text import MIMEText
from email.mime.base import MIMEBase
from email import encoders
import sys
import os

def send_email(file_path):
    sender_email = "" # removed for submission and privacy purposes
    sender_password = "" # removed for submission and privacy purposes
    receiver_email = "" # removed for submission and privacy purposes

    subject = "Motion Detected - Video Alert"
    body = "Motion detected. Video attached."

    msg = MIMEMultipart() # MIMEMultipart object to hold different parts of the email information (like sender, recipient, body, attachments, etc)
    msg['From'] = sender_email # sender email
    msg['To'] = receiver_email # recipient email
    msg['Subject'] = subject
    msg.attach(MIMEText(body, 'plain')) # body text of the email

    with open(file_path, 'rb') as attachment: # opens the file in read-binary mode
        mime_base = MIMEBase('application', 'octet-stream') # MIMEBase object to represent the attachment
        mime_base.set_payload(attachment.read()) # set the payload (the actual content of the attachment) as the attachment's content
        encoders.encode_base64(mime_base) # encode the attachment's payload in base64 (had to look this up, it's for email attachments)
        mime_base.add_header('Content-Disposition', f'attachment; filename={os.path.basename(file_path)}') # header for attachment, specifies filename
        msg.attach(mime_base) # attach the attachment to the email

    with smtplib.SMTP('smtp.gmail.com', 587) as server: # SMTP server object to send the email
        server.starttls() # start the server in TLS
        server.login(sender_email, sender_password) # login to the server
        server.send_message(msg) # send the email
        print(f"Email sent successfully to {receiver_email}.") # output success message if email is sent

if __name__ == "__main__":
    if len(sys.argv) != 2: # only one argument should be passed to the script
        print("Incorrect number of arguments passed") # output error message if more than one argument is passed
        sys.exit(1)

    file_path = sys.argv[1] # get the file path from the command line arguments
    if not os.path.exists(file_path): # check if the file exists
        print(f"File does not exist") # output error message if file does not exist
        sys.exit(1)

    send_email(file_path)
