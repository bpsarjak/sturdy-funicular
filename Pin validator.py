while True:
    try:
        pin=input("Enter your pin:")
        if len(pin)!=4:
         print("Pin must be four digits")
         continue
        
        if pin[0]=="0":
         print("Pin should not start with zero")
         continue
        
        if pin[0]==pin[1]==pin[2]==pin[3]:
         print("Try using a strong Pin")
         continue
        intpin=int(pin) 
    except ValueError:
        print("Pin must be all numbers")
        continue
        
    print("Pin accepted")
    break