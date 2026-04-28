# Motion Detection System

A real-time motion detection system built with C++ and Python, developed and tested on a Raspberry Pi. Monitors a webcam feed, automatically records video clips when movement is detected, and emails the footage to a configured recipient.

## How It Works

The C++ program continuously reads frames from the webcam and detects motion by converting each frame to grayscale, applying Gaussian blur, and computing the absolute difference between the current and previous frame. If any contour in the difference exceeds 500px², a recording begins. Once 50 consecutive frames pass with no motion, the recording stops and the Python script is called to send the clip via email.

## Requirements

- Linux (tested on Raspberry Pi OS and Ubuntu)
- OpenCV 4.x
- Python 3
- Gmail account with [App Password](https://myaccount.google.com/apppasswords) enabled
- `make` and `g++`

### Install OpenCV (Debian/Ubuntu/Raspberry Pi OS)

```bash
sudo apt update
sudo apt install -y libopencv-dev python3
```

## Setup

**1. Clone the repo**
```bash
git clone https://github.com/YOUR_USERNAME/motion-detection.git
cd motion-detection
```

**2. Add your email credentials to `send_email.py`**

Open `send_email.py` and fill in:
```python
sender_email = "your_gmail@gmail.com"
sender_password = "your_app_password"
receiver_email = "recipient@example.com"
```

> Gmail requires an **App Password**, not your account password. Generate one at [myaccount.google.com/apppasswords](https://myaccount.google.com/apppasswords) (requires 2FA enabled).

**3. Compile**
```bash
make
```

**4. Run**
```bash
./motion_detection
```

## Usage

Once running, the program will:

1. Open the webcam and begin monitoring
2. Print `Motion detected!` and start recording when movement is found
3. Save the clip as a timestamped `.mp4` (e.g. `motion_1712345678.mp4`)
4. Stop recording after 50 frames of no movement
5. Automatically email the clip to the configured recipient

Press `Ctrl+C` to stop the program.

## Project Structure

```
motion-detection/
├── motion_detection.cpp   # C++ motion detection and recording logic
├── send_email.py          # Python email notification script
├── Makefile               # Build config
└── README.md
```

## Notes

- The webcam is opened using V4L2 (`cv::CAP_V4L2`). If your camera isn't detected, try changing the device index in `motion_detection.cpp` from `0` to `1` or `2`.
- Recorded clips are saved to the working directory.
- Make sure `send_email.py` is in the same directory as the compiled binary, as it is called directly by the C++ program.
