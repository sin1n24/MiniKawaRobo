---
layout: default
title: "FAQ"
nav_order: 80
description: "Common questions about Mini Kawarobo: tools, cost, parts, licensing, taking part in tournaments and more."
image: /assets/ogp/en/faq.jpg
---

# Frequently Asked Questions (FAQ)

Common questions about Mini Kawarobo and their answers. If your question is not here, feel free to ask through [GitHub Issues](https://github.com/sin1n24/MiniKawaRobo/issues) or [X](https://x.com/sin1west).

Prices are approximate prices in Japan.

1. TOC
{:toc}

---

## For beginners

### Q1. What tools do I need to build a Mini Kawarobo?

A. The tools below are useful. Depending on the parts you choose, you may not need them.

- **Soldering iron** - Needed if you assemble a circuit board kit
- **Screwdrivers** - For screws, if you use any (Phillips and flat)
- **Nippers** - For cutting wires and plastic
- **3D printer** - Needed if you make your own frame (not needed if you use a ready-made kit)

### Q2. Can a beginner build one? How hard is it?

A. Yes, beginners can build one. Mini Kawarobo is designed to be easy to enter, so you can learn step by step.

**Rough levels:**
- **Beginner**: A minimal setup that combines ready-made kits (Servo Kit 360 + M5Capsule) with an existing program
- **Intermediate**: A slightly more complex setup with an M5Atom S3, a servo connection board, a LiPo battery and so on
- **Advanced**: Your own 3D-printed frame with an original mechanism

If you are a beginner, we recommend starting with ready-made kits (see [Mini Capsule Robo](../showcase/showcase.md)).

### Q3. What is the minimum cost?

A. For a minimal setup, expect roughly the following.

| Part | Price |
| :--- | :--- |
| [M5Capsule](https://ssci.to/9272) (controller with built-in battery) | about 3,850 yen |
| [Servo Kit 360](https://ssci.to/6479) (frame + servos) | about 1,700 yen |
| [5-servo connection board kit](https://ssci.to/11121) | about 1,000 yen |
| **Total** | **about 6,550 yen** |

### Q4. Do I need to know programming?

A. Not for basic driving.
With a smartphone app such as UGOKU Pad or Blynk, you can drive the robot without coding.
A [beta version of programs for a small controller and robot](https://sin1.studio/blog/2025-10-18-231400/) is also available (Japanese).

If you want more advanced behavior, such as automatic control or sensors, basic knowledge of Python or block programming is helpful.

---

## Technical questions

### Q5. Which microcontroller board should I choose?

A. The M5Stack series is convenient for Mini Kawarobo. The main options are:

| Board | Features | Price |
| :--- | :--- | :--- |
| **M5Atom Lite** | Smallest, cheap | about 1,500 yen |
| **M5Atom S3** | More powerful than the Lite, can take a camera | about 2,800 yen |
| **M5Capsule** | Built-in battery, simple wiring | about 3,850 yen |

We recommend the **M5Capsule** for beginners, and the **M5Atom Lite** if cost matters most.

### Q6. Which servo should I choose?

A. The rules require micro servos (about 12 mm wide). The main options are:

| Servo | Features | Use |
| :--- | :--- | :--- |
| **FS90 (180° rotation)** | Standard, cheap | Moving arms |
| **FS90R (360° rotation)** | Continuous rotation, for driving wheels | Moving, turning |
| **Servo Kit 360** | Comes with a frame, good for beginners | Overall movement |

Combine several servos for more complex movement.

### Q7. Which type of battery should I choose?

A. It depends on your robot and your experience.

| Battery type | Pros | Cons | Recommended for |
| :--- | :--- | :--- | :--- |
| **Dry cells** | Easy to get, safe | Heavy, limited capacity | Beginners |
| **Small LiPo battery** | Light, high output | Charging needs care, risk of fire | Experienced builders |
| **Built into M5Capsule** | Simple wiring | Limited capacity | Beginner to intermediate |

**Important**: Take great care with charging and wiring when you use LiPo batteries. Use ones with a protection circuit, and make sure you understand the risk of fire.

### Q8. Can I build one without a 3D printer?

A. Yes. You have these options:

1. **Use a ready-made kit (such as Servo Kit 360)** - It comes with a frame, so you can assemble it right away
2. **Use a 3D printing service** - Send them the design data and have it printed
3. **Make the body by hand** - Plastic sheet thin enough to cut with scissors works too

### Q9. What about the license?

A. The Mini Kawarobo source code, design data and documents published directly on this website are released under the MIT License.

For what is published directly on this site, you are free to:
- Use it, commercially or not
- Modify it and create derivative works
- Redistribute it

Strictly speaking, you need to keep the copyright and license notices. If that is hard to do, we think a short mention such as "This event is based on Mini Kawarobo" is enough.

In that case, please also introduce the official Mini Kawarobo website with a link or QR code.

Note that the license does not cover external pages linked from this site. Please follow the license of each linked page.

---

## Competitions and events

### Q10. How do I take part in a Mini Kawarobo tournament?

A. Mini Kawarobo tournaments are often held as part of larger events, such as 3D printer meetups.

Some are organized by me, and others can be organized (freely) by anyone.

**How to join:**
1. Check the [Tournaments](archive.md) page for upcoming events
2. Tell the organizer that you want to take part
3. Bring your robot on the day

Details are announced on [X](https://x.com/sin1west) with #ミニかわロボ and on the [blog](https://sin1.studio/blog/category/ミニかわロボ/) (Japanese).

### Q11. Where can I find the detailed rules?

A. See the [Rules](rule.md) page. The main limits are:

- **Size**: 100 mm × 150 mm or less (at the start)
- **Weight**: 150 g or less (170 g or less for beginners or robots using AAA batteries)
- **Power**: Micro servos only (about 12 mm wide)
- **Winning**: Flip your opponent for a count of 5, or push it out of the ring

The rules may be updated once a year, in April.

### Q12. How much time do I get to repair a broken robot?

A. The recommended repair time is **5 minutes**. It may differ between tournaments, so check with the organizer beforehand.

Your match may be moved back to give you time, but if that happens so often that the schedule stops working, you may lose the match.

### Q13. I want to organize a tournament. Do I need permission? Are there any restrictions?

A. You don't need permission, and there are no restrictions. We would be happy if you shared the event on X with the hashtag #ミニかわロボ.

---

## Community and information

### Q14. Can I see robots built by other people?

A. Yes, here:

1. **[Robot Gallery](../showcase/showcase.md)** - Robots introduced on this site
2. **[Build Stories](../showcase/articles.md)** - Detailed articles by builders
3. **[Tech Notes](tips.md)** - Detailed build records on blogs and note
4. **[Organizer's X account](https://x.com/sin1west)** - The latest robots and events
5. **[The hashtag on X](https://x.com/search?q=＃ミニかわロボ&src=typed_query)** - The latest robots and events
6. **[Blog](https://sin1.studio/blog/category/ミニかわロボ/)** - Detailed technical articles

They may give you new ideas for your own robot.

### Q15. How can I share my robot?

A. You can add it to the Robot Gallery with the **[registration form](https://forms.gle/xwG7DzkVWiRUbbFR8)** (in Japanese; you need to log in with a Google account). You can also share it in these ways:

1. **X (Twitter)** - Mention [@sin1west](https://x.com/sin1west) or post with the hashtag #ミニかわロボ
2. **Blog** - Publish your build record on your own blog and share it on social media
3. **GitHub Issues** - Suggest it in our [repository](https://github.com/sin1n24/MiniKawaRobo/issues)

### Q16. Where can I get technical support?

A. In the places below. We may not always have time to reply for 2, 3 and 4.

1. **[Mini Kawa Bot](bot.md)** - An AI answers your questions 24 hours a day
2. **[GitHub Issues](https://github.com/sin1n24/MiniKawaRobo/issues)** - Bug reports and feature requests
3. **[X](https://x.com/sin1west)** - Questions and advice
4. **[Blog comments](https://sin1.studio/blog/category/ミニかわロボ/)** - Questions about articles
5. **Community events** - Ask in person at a tournament or workshop
6. **Seminars and lectures** - Paid technical training and hands-on sessions are available. Please contact us through our [website](https://sin1.studio/)

### Q17. Can I ask you to give a lecture or run a workshop? (paid)

A. Yes, as a paid service. Schools, robot classes, company training, events, local government training programs: please ask, whatever the audience or size.

The main services are:

1. **Teaching technical workshops and hands-on sessions** - Building a Mini Kawarobo, or practical training with microcontrollers and 3D printers
2. **Planning and running robot competitions** - Holding a tournament in a class or company, designing the rules and support on the day
3. **Advisory contracts** - Ongoing help with developing teaching materials and technical questions

Because it teaches the basics of 3D modeling and robot building cheaply and quickly, Mini Kawarobo also works well as a first step toward larger robot contests.

We will give you a quote based on the contents, size and location. Please contact us through our [website](https://sin1.studio/).

### Q18. I can't find the information I'm looking for.

A. Use the **search bar** at the top of the page (inside the menu on mobile). You can search for part names, rule terms and so on.

---

If you have any questions, feel free to contact us. This FAQ is updated from time to time.
