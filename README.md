# LBYARCH MP 2  
Members:  
Stefan Domingo S25A  
Martin Gamilla S25E
# Disclaimer  
This program was built and tested in Visual Studio 2022, upon our own testing newer versions such as Visual Studio 2026 may require you to reconfigure your build tools. If that is the case then follow the succeeding instructions:  
1. In the Solution Explorer right click the solution and select "Retarget Solution"  
2. A screen will popup that will prompt you to upgrade the platform toolset, it is labeled "Upgrade to Platform Toolset (v145), MSVC Build Tools for x64/x86 (Latest)"
3. Tick the box with the solution's name "LBYARCHMP2" then click apply on the top right.

# Introduction  
A grayscale image is internally represented as a 2 dimensional array. Size is defined by the number of pixels in a row (width), and number of pixels in a column (height). Each cell represents the pixel value. Pixel values in grayscale are represented as white, black, and shades of gray using different numerical data type representation depending on the library used.   
Some Libraries represent using 8 bit unsigned integer. 0 for black, 255 for white, 64 light gray, 191 dark gray, and all other gray values in between.  
Image =   
64,  89,  114, 84  
140, 166, 191, 84  
216, 242, 38,  84  
Some Image Processing Libraries represent grayscale images as having single float based pixel values between 0 to 1. 0 for black, 1 for white, 0.25 light gray, 0.75 darker gray, and all other gray values in between.  
Image =  
0.25, 0.35, 0.45, 0.33  
0.55, 0.65, 0.75, 0.33  
0.85, 0.95, 0.15, 0.33  
To enable using different image processing libraries simultaneously, conversion from one format to the other has to be done. Perform Mapping from uint8 based integer grayscale to single precision float representation. Each pixel is calculated using ratio and proportion equation  
f/i = 1/255  
Where f is the float based pixel value and i is the integer based pixel value  
**Task**  
Implement a program that converts the grayscale image representation from int based to float based using C and x86 assembly language. Implement the function imgCvtGrayInttoFloat().

# Program Demo  
[Youtube Link](https://youtu.be/vD4WoZE-w7o])

# Example of program output
The program prints two different arrays each loop. One array is computed using C and the other is with Assembly, this is to verify that Assembly's implementation of the function is correct as we are using C as the baseline expected output.  
![Correctness Check](MP2SS/CorrectnessCheck.png)

# Program Analysis  
For the analysis portion the program was executed 3 times with 3 differing row and column values:  
*1st run* rows=columns=10 i.e. 10x10 array with 100 elements    
*2nd run* rows=columns=100 i.e. 100x100 array with 10000 elements    
*3rd run* rows=columns=1000  i.e. 1000x1000 array with 1000000 elements  

Our initial hypothesis going into this is that Assembly will always have the faster execution time due to it interfacing more closely with hardware.  

## Key findings  
For the 1st run of the program average execution time for both C and Assembly implementations were essentially the same at 0.003 seconds. This is most likely due to the task being computationally simple or light that no real difference could be measured.  
![10x10](MP2SS/10x10.png)  
For the 2nd run of the program Assembly is just marginally faster than C only by 0.001 seconds, with the amount of computations basically being multiplied hundredfold, a clear difference, however minute, was measured.  
![100x100](MP2SS/100x100.png)  
For the 3rd run of the program we can clearly see Assembly taking the lead in terms of execution time, a sizable difference of over 0.1 seconds was measured. We can even see on the 30th loop Assembly executed over a half second faster than C.  
![1000x1000](MP2SS/1000x1000.png)  
## Conclusion
Our brief analysis confirmed our original hypothesis that Assembly computes faster than C although this performance difference between the two languages is only really noticeable when doing extremely heavy computations.
