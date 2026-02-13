#login eligibility checker
while True:
    try:
     age=int(input("Enter your age:"))
     if age>=18:
          break
     print("You must be 18 years old or above")
    except ValueError:
     print("You must enter a number")
while True:
     username=input("Enter the username:")
     if username!="":
         break
     print("You must enter something")
while True:
     password=input("Enter the password:")
     if len(password)>=6:
         break
     print("password must consist at least 6 characters")
print("Login successful")