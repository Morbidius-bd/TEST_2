import cv2
import numpy as np
import pyautogui
import time

# 1. Start the laptop webcam
cap = cv2.VideoCapture(0)

# 2. HSV color range for a yellow banana peel
lower_yellow = np.array([18, 90, 90])
upper_yellow = np.array([35, 255, 255])

last_signal = None  # Remembers the previous state so we don't spam Wokwi

print("Starting in 3 seconds... Click inside Wokwi's Serial Monitor input box now!")
time.sleep(3)

while True:
    success, frame = cap.read()
    if not success:
        break

    hsv = cv2.cvtColor(frame, cv2.COLOR_BGR2HSV)
    yellow_mask = cv2.inRange(hsv, lower_yellow, upper_yellow)
    yellow_pixels = cv2.countNonZero(yellow_mask)

    # 3. Decide signal ('0' = Banana Peel, '1' = Object1
    # 1
    # 1
    # / Clear)
    if yellow_pixels > 3000:
        signal = "0"
        status_text = "0 -> Banana Peel/Banana/Yellow object (Close Gate)"
        color = (0, 0, 255)
    else:
        signal = "1"
        status_text = "1 -> Object/Clear (Open Gate)"
        color = (0, 255, 0)

    # 4. Send signal to Wokwi ONLY when the detected object changes
    if signal != last_signal:
        pyautogui.write(signal)
        pyautogui.press("enter")
        last_signal = signal
        print(f"Sent to Wokwi: {signal}")

    cv2.putText(frame, status_text, (15, 40), cv2.FONT_HERSHEY_SIMPLEX, 0.8, color, 2)
    cv2.imshow("Mechatronics Vision", frame)

    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()