#include <iostream>
#include <iomanip>
using namespace std;

//Function Declaration
double getPrice(int);
double calculateDiscount(int, double);
void computeAmounts(double& roomPrice, double& discount, int& nights, double& subTotal, double& total);
double applyPromo(double addDiscRate, double total);
void displayMessage(double& grandTotal);
void displaySummary(double& roomPrice, int& nights, double& subTotal, double& discountRate, double& discount, double& total);


int main()
{
	int roomType, nights;
	double roomPrice{}, subTotal, discountRate{}, discount, addDiscRate{}, promoDisc, total, grandTotal = 0.00;
	char promoCode, newBooking;

	cout << fixed << setprecision(2);

	do {
		cout << "=========================================\n\n";
		cout << "    FTMK GRAND HOTEL BOOKING SYSTEM\n\n";
		cout << "=========================================\n\n";
		cout << "1. Standard Room - RM150.00 per night\n";
		cout << "2. Deluxe Room   - RM200.00 per night\n";
		cout << "3. Suite Room    - RM300.00 per night\n\n";
		cout << "-----------------------------------------\n\n";

		//receive roomType
		do {
			cout << "Enter room type (1-3): ";
			cin >> roomType;

			if (roomType == 1) {
				cout << "\n\nYou selected Standard Room. \n\n";
			}
			else if (roomType == 2) {
				cout << "\n\nYou selected Deluxe Room. \n\n";
			}
			else if (roomType == 3) {
				cout << "\n\nYou selected Suite Room. \n\n";
			}
			else {
				cout << "\nInvalid input. Please enter the room type (1-3).\n\n";
			}
		} while (roomType < 1 || roomType > 3);

		//receive nights
		do {
			cout << "\nEnter number of nights: ";
			cin >> nights;

			if (nights < 1) {
				cout << "\nInvalid input. Please enter again.\n\n";
			}
		} while (nights < 1);

		//call getPrice function
		roomPrice = getPrice(roomType);

		//call calculateDiscount
		discount = calculateDiscount(nights, roomPrice);

		//call computeAmounts
		computeAmounts(roomPrice, discount, nights, subTotal, total);

		//input for promo code
		do {
			cout << "\n\nDo you have a promo code? (Y for Yes / N for No): ";
			cin >> promoCode;

			if (promoCode == 'n' || promoCode == 'N') {
				addDiscRate = 0.00;
			}
			else if (promoCode == 'y' || promoCode == 'Y') {
				addDiscRate = 10.00;
			}
			else {
				cout << "\n\nInvalid input.";
			}
		} while (promoCode != 'n' && promoCode != 'N' && promoCode != 'y' && promoCode != 'Y');

		//call applyPromo
		promoDisc = applyPromo(addDiscRate, total);
		discountRate += addDiscRate; //update discountRate
		discount += promoDisc; //update discount
		total -= promoDisc; //update Total

		//call displaySummary
		displaySummary(roomPrice, nights, subTotal, discountRate, discount, total);

		cout << "Add a new booking? Enter 'y' if yes: ";
		cin >> newBooking;

		if (newBooking == 'y' || newBooking == 'Y') {
			cout << "\n\n\nNew Booking:\n\n";
		}
	} while (newBooking == 'y' || newBooking == 'Y');

	//call displayMessage
	grandTotal += total;
	displayMessage(grandTotal);

	return 0;
}
//getPrice Func. Definition
double getPrice(int roomType)
{
	double roomPrice = 0.00;
	if (roomType == 1) {
		roomPrice = 150.00;
	}
	else if (roomType == 2) {
		roomPrice = 200.00;
	}
	else {
		roomPrice = 300.00;
	}
	return roomPrice;
}
//calculateDiscount Func. Definition
double calculateDiscount(int nights, double roomPrice)
{
	double discountRate, discount;
	if (nights >= 1 && nights <= 2) {
		discountRate = 0.00;
	}
	else if (nights >= 3 && nights <= 5) {
		discountRate = 5.00;
	}
	else {
		discountRate = 10.00;
	}

	discount = (discountRate / 100) * (nights * roomPrice);

	return discount;
}
//computeAmounts Func. Definition
//subtotal, discount, after discount per nights, pass by reference
void computeAmounts(double& roomPrice, double& discount, int& nights, double& subTotal, double& total)
{
	subTotal = roomPrice * nights;
	discount = calculateDiscount(nights, roomPrice);
	total = subTotal - discount;
}
//applyPromo Func. Definition
double applyPromo(double addDiscRate, double total)
{
	double promoDisc;
	promoDisc = (addDiscRate / 100) * total;
	return promoDisc;
}
//displaySummary Func. Definition
void displaySummary(double& roomPrice, int& nights, double& subTotal, double& discountRate, double& discount, double& total)
{
	cout << "\n\n\n------------------ BOOKING SUMMARY ------------------\n\n";
	cout << "Price per Night : RM" << roomPrice << endl;
	cout << "\nNights Stayed   : " << nights << endl;
	cout << "\nSubtotal        : RM" << subTotal << endl;
	cout << "\nDiscount (" << discountRate << "%): RM" << discount << endl;
	cout << "-----------------------------------------------------\n\n";
	cout << "Final Total     : RM" << total << endl;
	cout << "-----------------------------------------------------\n\n";
}
//displayMessage Func. Definition
void displayMessage(double& grandTotal)
{
	if (grandTotal > 1200) {
		cout << "VIP CUSTOMER: You are eligible for free airport pickup!";
	}
	else if (grandTotal < 300) {
		cout << "Enjoy your vacation.";
	}
	else
		cout << "Thank you for booking with FTMK Grand Hotel.";

	cout << "\n\n=====================================================\n\n";
}