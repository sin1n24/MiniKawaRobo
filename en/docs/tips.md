---
layout: default
title: "Tech Notes"
nav_order: 60
description: "Sample code, design data and articles that help you design, build, program and drive a Mini Kawarobo."
image: /assets/ogp/en/tips.jpg
---

# Tech Notes

Technical information that helps you build a Mini Kawarobo, mainly published articles. **Unless noted otherwise, the articles are in Japanese.** Your browser's translation feature may help.

1. TOC
{:toc}

---

## Sample code

Sample programs that run a Mini Kawarobo are being published in the **`samplecode`** directory of our repository.

- **[MiniLeopard](https://github.com/sin1n24/MiniKawaRobo/tree/main/samplecode/MiniLeopard#english)** - Robot software (PlatformIO / ESP32), with instructions in English
- **[See the samplecode/ directory](https://github.com/sin1n24/MiniKawaRobo/tree/main/samplecode)**

---

## Building and operation guides

### [Key points of designing, building, driving and running a Mini Kawarobo](https://sin1.studio/blog/2023-12-18-000338/)
A general guide by the developer. It covers mechanics, electronics, software, driving and operation, with practical know-how such as protecting servos and handling LiPo batteries.

### [I built a Mini Kawarobo! | Suho](https://note.com/r_m_s_8573/n/n0a02cd8ad297)
A report on taking part in a mini tournament. It is full of original ideas that are useful for design, such as an easy-to-assemble body using snap fits and a mechanism for swapping wheels.

---

## Control and programming

### [Driving a Mini Kawarobo with the M5 series (for beginners) | Exem](https://note.com/exem/n/n4e82001dec61)
How to control a robot with the M5Stack series and a PS4 controller. It carefully explains installing the Arduino IDE, setting up the environment and choosing between control programs.

### [Code for driving a Mini Kawarobo with M5ATOM (advanced) | Exem](https://note.com/exem/n/nb0adce424a60)
A more detailed programming example using the M5ATOM Matrix. It explains how the source code is structured, for people who want to customize further.

---

## Hardware and design

### [Servo connection board for M5StickC+/Atom/Capsule](https://sin1.studio/blog/2024-01-03-010304/)
A board made for connecting servos to a microcontroller efficiently. It covers how the height was kept low, the design of the power lines and the features of each microcontroller.

### [Double helical (herringbone) gears](https://sin1.studio/blog/2024-03-12-231830/)
The advantages of herringbone gears, which 3D printing makes easy, and what to watch out for in the design. They are strong, don't slip sideways easily and look cool.

### [Small joystick controller for M5ATOM S3](https://sin1.studio/blog/2025-01-24-005304/)
How to build a dedicated controller. The parts list, an assembly video and sample code for the M5AtomS3 are available.

---

## Design data

Design data you can use to 3D print a robot or a ring (MakerWorld):

- **[Mini Kawarobo prototype](https://makerworld.com/en/models/795780-mini-kawa-robot#profileId-1113049)** - The very first trial robot
- **[Ring for Mini Kawarobo](https://makerworld.com/en/models/795782-obstacles-for-tabletop-robot-fields#profileId-1112904)** - The shape of the ring is not specified, so use this as a reference
- **[Base for the ring](https://makerworld.com/en/models/1830107-robot-ring-base#profileId-1954183)** - Not required, but a raised ring makes it easier to judge matches

---

If anything is unclear, feel free to ask through [GitHub Issues](https://github.com/sin1n24/MiniKawaRobo/issues) or [X](https://x.com/sin1west).
