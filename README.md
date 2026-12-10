# AlSee 0.95 Beta

**Originally coded for BeOS by Ryan Westphal**

This program is completely free.  You can contact me at ryanw@csh.rit.edu.

*Adapted for RenkuOS by Michel Clasquin-Johnson, using FreeBuff.*

This is a small image viewer with Previous/Next functions, drag and drop support and bi-directional buffering so previous and next images are loaded while you are looking at the current one.  I wrote this because I couldn't find any that I liked.  

## Notes:  
- Use the left or down cursor key for previous, and the right or up cursor key for next.
- When clicking on Previous or Next in the menu bar, the cursor stays over the button.
- You will have to associate file types with AlSee yourself via	the FileTypes preferences panel.

**If No Resize is unchecked:**  
- If an image is too big, it is scaled to fit the screen.
- Checking Maintain Ratio will cause each side to scale equally.
- All images appear in the center of the screen regardless of where	you moved the window.

**If No Resize is checked:**  
- Checking No Resize override Maintain Ratio because the window does not change size or position, therefore cannot maintain a ratio.
- You can click and drag the image around inside the window to view	more of it and resize the window yourself.

**Build (RenkuOS x86_64):**  
`mkdir build && cd build && cmake .. && make`  
The binary is `build/AlSee`. `make clean` removes the objects.
