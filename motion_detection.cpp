#include <opencv2/opencv.hpp>
#include <iostream>
#include <ctime>
#include <cstdlib>

std::string generateFilename() { // creates filename for video
    std::time_t now = std::time(0);
    return "motion_" + std::to_string(now) + ".mp4"; // creates filename with timestamp (it wouldn't work when i tried to format it like mmddyy so i just stuck with this)
}

int main() {
    std::cout << "Starting motion detection..." << std::endl; // start statement

    cv::VideoCapture cap(0, cv::CAP_V4L2); // opens my webcam

    std::cout << "Webcam opened successfully!" << std::endl; // prints success statement

    cv::Mat frame, gray, blur, prevGray, diff; // creates mats for the frames
    cv::VideoWriter writer; // creates video writer
    bool recording = false; // initializes recording to false
    int noMotionFrames = 0; // initializes no motion frames to 0
    std::string currentFilename; // declares current filename

    while (true) {
        cap >> frame; // captures frame while webcam is open
        if (frame.empty()) { // checks if frame is empty (like if my webcam can't be accessed/isn't working)
            std::cerr << "Error: Camera malfunction/inaccessible" << std::endl;
            break;
        }

        cv::cvtColor(frame, gray, cv::COLOR_BGR2GRAY); // converts frame to grayscale
        cv::GaussianBlur(gray, blur, cv::Size(21, 21), 0); // blurs frame (noise reduction)

        if (!prevGray.empty()) { // checks if previous frame is empty
            cv::absdiff(prevGray, blur, diff); // calculates difference between previous frame and current frame

            cv::Mat thresh; // declares threshold mat
            cv::threshold(diff, thresh, 25, 255, cv::THRESH_BINARY); // applies threshold to difference mat

            std::vector<std::vector<cv::Point>> contours; // vector of vectors for contours
            cv::findContours(thresh, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE); // finds contours in threshold mat to detect motion

            bool motionDetected = false; // initializes motion detected to false

            for (const auto &contour : contours) { // loops through contours
                if (cv::contourArea(contour) > 500) { // checks if contour area is greater than 500 (used to ignore small/negligible movements)
                    motionDetected = true; // sets motion detected to true if contour area is greater than 500
                    break;
                }
            }

            if (motionDetected) {
                std::cout << "Motion detected!" << std::endl; // notifies user of motion detection
                noMotionFrames = 0; // resets no motion frames to 0

                if (!recording) { // if not recording, start recording
                    currentFilename = generateFilename();
                    writer.open(currentFilename, cv::VideoWriter::fourcc('M', 'J', 'P', 'G'), 30, frame.size()); // opens video writer with filename, codec, fps, and frame size (had to look up codec things)
                    if (!writer.isOpened()) {
                        std::cerr << "Could not open video writer" << std::endl; // error message if video writer can't be opened
                        break;
                    }
                    recording = true; // starts recording
                    std::cout << "Recording started: " << currentFilename << std::endl;
                }

                writer.write(frame); // writes frame to video
            } else if (recording) { // if already recording and no motion detected, stop recording
                noMotionFrames++;

                if (noMotionFrames > 50) { // if no motion detected for 50 frames, stop recording
                    std::cout << "No more motion detected. Stopping recording." << std::endl;
                    writer.release();
                    recording = false; // sets recording to false

                    std::string emailCommand = "python3 send_email.py " + currentFilename; // creates command to send email with filename
                    std::cout << "Sending email notification for " << currentFilename << "..." << std::endl; // notifies user of email notification
                    int result = std::system(emailCommand.c_str()); // sends email notification using compiled python script
                    if (result != 0) {
                        std::cerr << "Failed to send email." << std::endl; // result should be 0 if email was sent successfully
                    }
                }
            }
        }

        prevGray = blur.clone(); // saves the current frame for comparison in the next iteration (next frame)
    }

    cap.release(); // releases webcam
    writer.release(); // releases video writer
    std::cout << "Exiting motion detection." << std::endl; // ends motion detection
    return 0;
}
