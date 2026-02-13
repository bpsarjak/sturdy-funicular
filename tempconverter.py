#python temp convertor
while True:
    try:
     t=float(input("Enter the temperature:"))
     break
    except ValueError:
     print("Please enter a valid input")
unit=input("Celsius,Fahrenheit or Kelvin (C/F/K) :").upper()

if unit=="C":
     m=input("What do you want to convert to Fahrenheit or Kelvin?(F/K):").upper()
     if m=="F":
        t=(9*t)/5+32
        print(f"The temperature in Fahrenheit is: {round(t,2)}")
     elif m=="K":
        t=t+273.15
        print(f"The temperature in Kelvin is: {round(t,2)}")
     else:
        print("Invalid entry")
elif unit=="F":
     m=input("What do you want to convert to Celsius or Kelvin?(C/K):").upper()
     if m=="C":
        t=(t-32)*5/9
        print(f"The temperature in Celsius is: {round(t,2)}")
     elif m=="K":
        t=(t+459.67)*5/9
        print(f"The temperature in Kelvin is: {round(t,2)}")
     else:
        print("Invalid entry")
elif unit=="K":
     m=input("What do you want to convert to Celsius or Fahrenheit?(C/F):").upper()
     if m=="C":
        t=t-273.15
        print(f"The temperature in Celsius is: {round(t,2)}")
     elif m=="F":
        t=(t-273.15)*9/5+32
        print(f"The temperature in Fahrenheit is: {round(t,2)}")
     else:
        print("Invalid entry")
else:
    print("You must enter a valid temperature unit")