# 🎤 Qt Live Audio Viewer (Widgets Only)

A simple **real-time microphone visualizer** made with **Qt Widgets** (no QML).  
It captures live audio from your microphone, measures loudness, and draws the waveform as you speak.

---

## 🧠 Overview

This project demonstrates how to:
- Capture live mic input using `QAudioSource`.
- Compute the **RMS (Root Mean Square)** loudness of the signal.
- Display the loudness as a **progress bar**.
- Plot the waveform on a custom **canvas widget** that updates in real time.

When you click **Start**, the app begins listening to the microphone.  
As you speak:
- The **progress bar** moves according to how loud your voice is.  
- The **waveform** shows the shape of your voice signal dynamically.  
Click **Stop** to release the mic and reset the display.

All of this is done in pure Qt C++ — no QML or external audio libraries.

---

## 🛠️ How to Run

### 1. Clone the Repository and build and run
```bash
git clone https://github.com/<your-username>/QtAudioViewer.git
cd QtAudioViewer

mkdir build && cd build
cmake ..
cmake --build .
./AudioViewer
