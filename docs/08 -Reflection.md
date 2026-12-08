# Reflection

## Lessons Learned

Throughout the RadioLink project, our team learned that designing and building an embedded communication system requires much more than getting individual circuits to work. The biggest challenge was making sure that all four individual subsystems could work together as one system while following the project's electrical and design requirements. As the project progressed, we learned the importance of planning, communication, documentation, and testing before moving forward with hardware assembly.

1. **System integration requires consistent planning.** One of the most important lessons we learned was that individual subsystems cannot be designed entirely independently when they are expected to work together. Our team had to coordinate component selections, communication signals, connector pinouts, and power requirements to ensure that everything would be compatible during final integration.

2. **Power distribution needs to be considered early in the design process.** We learned that power requirements can significantly affect the overall system architecture. Our team initially considered sharing a regulated 5 V supply, but later had to update the design so that each subsystem included its own LM7805 voltage regulator. This reinforced the importance of understanding voltage requirements, current consumption, and power distribution before finalizing a design.

3. **Design reviews are an important part of engineering.** Feedback from our external design review helped us identify areas that needed improvement before manufacturing and assembly. Recommendations involving additional test points, spare GPIO connections, resistor wattage ratings, and capacitor voltage ratings showed us that a circuit can appear complete while still missing important design considerations.

4. **Documentation should be updated alongside the actual design.** We learned that schematics, block diagrams, power budgets, component selection pages, and PCB layouts must all reflect the same design decisions. When a component or connection changes, the related documentation needs to be updated as well. Keeping everything consistent makes it easier for teammates, instructors, and reviewers to understand the system.

5. **Understanding component datasheets is essential.** Selecting components involves more than finding something that appears to meet the basic requirements. We learned to pay closer attention to operating voltages, current limitations, pin configurations, capacitor ratings, resistor power ratings, and component compatibility. Understanding these specifications helped us make better decisions when selecting and connecting hardware.

6. **PCB layout requires careful attention to physical and electrical details.** Working in KiCad taught us that completing a schematic is only one part of the design process. Component placement, trace widths, ground connections, clearances, footprints, mounting holes, and manufacturing requirements all affect the final board. We also learned that a PCB can pass an electrical design check while still having manufacturing issues that need to be addressed.

7. **Testing should happen throughout development rather than only at the end.** Our experience troubleshooting pushbuttons, temperature sensors, and other circuit connections showed us the value of testing individual components before integrating them into the complete system. Checking connections, verifying voltage levels, and using a multimeter can help identify problems before they become more difficult to troubleshoot.

8. **Hardware and software development depend on each other.** Working with the PIC18F57Q43 Curiosity Nano taught us that the software must be developed with the actual hardware connections in mind. Configuring GPIO pins, ADC inputs, and other peripherals through MPLAB X and MCC requires an understanding of how the physical circuit is connected. A mistake in either the wiring or software configuration can prevent an otherwise functional subsystem from operating correctly.

9. **Communication and teamwork are necessary for a successful project.** With four individual subsystems being developed simultaneously, our team had to communicate design changes, share technical information, and coordinate project requirements. We learned that waiting too long to communicate a problem or design change can create additional work for other team members. Regular updates and clearly defined responsibilities helped keep the project moving forward.

10. **Engineering involves troubleshooting and adapting to unexpected problems.** Not every design decision worked perfectly the first time. From correcting schematic requirements to addressing PCB manufacturing warnings and troubleshooting soldered connections, we learned that problems are a normal part of engineering. Being willing to revisit earlier decisions, research solutions, and make improvements was one of the most valuable experiences we gained from this project.

## Recommendations for Future Students

Based on our experience in EGR 304, there are several things we would recommend to students taking this class in the future. Preparing ahead of time and developing a solid understanding of the required software and hardware will make the project much more manageable.

1. **Become familiar with the required engineering software before the semester begins.** Students should spend time learning the basics of KiCad, MPLAB X, and the other software used throughout the course. Having some experience creating schematics, designing PCB layouts, and programming microcontrollers will save considerable time when project deadlines begin approaching.

2. **Review basic circuit analysis and microcontroller concepts.** Understanding voltage dividers, resistors, capacitors, operational amplifiers, voltage regulators, GPIO, ADC, and PWM will make designing and troubleshooting individual subsystems much easier. Students should also become comfortable reading datasheets and understanding the electrical limitations of their components.

3. **Start working on the project requirements and documentation early.** Students should carefully review the project specifications and begin organizing their block diagrams, schematics, component selections, and power budgets as early as possible. Waiting until the end to complete documentation can create unnecessary stress, especially when design changes require multiple pages to be updated.

4. **Communicate regularly with teammates and establish clear responsibilities.** Since each team member may be responsible for a different subsystem, it is important to agree on connector pinouts, communication signals, power requirements, and other shared design decisions early. Regular team meetings and progress updates can prevent misunderstandings and reduce problems during system integration.

5. **Test designs incrementally and leave enough time for troubleshooting.** Students should avoid waiting until their PCBs are manufactured and assembled before checking whether their circuits work. Testing individual components, verifying connections, checking power supplies, and reviewing designs before manufacturing can prevent significant problems later. It is also important to leave extra time for unexpected hardware issues, software errors, and PCB revisions.
