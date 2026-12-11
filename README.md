Welcome to the Final project for CIT 1154 C01, Assignment 5 - Structs and Classes.
This project askes us to finish the single player mode for our battleship program. I have built upon the Program from last time and added a ton of features. Things like random ship placement, high score tracking, a simple leader board that I would like to expand and make better in the future. 

So, let’s start, here is what you first see when opening my program. You’ll be asked to input a name. This can be any name you want, this will show up in the high score’s info section later. 
 <img width="334" height="41" alt="image" src="https://github.com/user-attachments/assets/df0159b2-bcc0-41bf-aae1-1a22e604a0d2" />


	Once a name has been inputted, this is what you’ll see next!
  <img width="975" height="736" alt="image" src="https://github.com/user-attachments/assets/0fb5d909-3b42-4ae6-b190-efea9f52f812" />

 
	An empty board is shown with the names of the ship’s and how many are left with their sizes in brackets. After that you’ll see your name, with your total shots, hits, misses and accuracy of your shots, which is 0 because you haven’t shot anything yet.
	Now, let’s start shooting! To shoot all you need to do is find a letter on the board, A-J and a number 1-10, input them one after another like so: A5, and your shot will be placed down. 
  <img width="975" height="638" alt="image" src="https://github.com/user-attachments/assets/61f33337-a265-445f-a6a5-d4e775612aa3" />

 
	Hits are colored green with a B, misses red with an X. as you take shots, your accuracy will be calculated, and your shots will be shown to you with their corresponding colors. 
  <img width="975" height="471" alt="image" src="https://github.com/user-attachments/assets/746d0b49-cf40-4a8b-8416-46a094030068" />

 
	Once you have found all the pieces of a ship, you will have sunk the ship. The program tells you how many shots it took for you to sink the ship from when you first hit it, and you’ll see how many ships are left over. 

	Any bad input is thrown out and show to you.
  <img width="831" height="147" alt="image" src="https://github.com/user-attachments/assets/ad116933-da3a-47e3-9e2e-5ea8fbc98d7f" />


	Towards the end of the game, your board may look like a Christmas board!
 
<img width="841" height="842" alt="image" src="https://github.com/user-attachments/assets/edd76be5-dd00-441e-86ee-c79667ac99f7" />

	Don’t worry too much about hitting the same spot repeatedly, the program simply throws it out and you can try hitting again. Your shots all stay the same.
 
<img width="827" height="928" alt="image" src="https://github.com/user-attachments/assets/be51f1d5-a116-4925-b9bc-653399d83ad8" />

	Once all ships have been found and sunk, you’ll get to see all the info and will be asked if you want to save your game to the file. 
  <img width="749" height="497" alt="image" src="https://github.com/user-attachments/assets/cdadde9a-b813-4547-83a6-865c56d772fe" />

 
	If yes, your game will be saved with the total shots like this:
  <img width="173" height="703" alt="image" src="https://github.com/user-attachments/assets/d9dc11ab-7141-4ffc-8285-73288597f49b" />

 
	Whether you say yes or no, you’ll then see the top ten scores saved as accuracy percentages. A percentage is calculated by taking your hits, so say 17 hits times 1000 to get a baseline without decimals, then divide that by the number of shots taken. So, in this case, take my hits: 17 *1000 = 17000/26 = 653, then I show that to you in percentage as 65%. Bringing the score up to the 1000’s avoids the need for decimals.

	The scores shown below are skewed do to testing and me getting 100% accuracy. A real good score would be around 40% or so. I might change this later to grade on a curve so things are more balanced. 
  <img width="571" height="498" alt="image" src="https://github.com/user-attachments/assets/0eae2412-7b97-4964-8690-bcb618626f21" />
<img width="229" height="681" alt="image" src="https://github.com/user-attachments/assets/4283c4d8-b386-4188-92db-10601e7b5c83" />

  
	You will then be able to see the info on the high score’s, this will show the player’s name, total shots taken, hits, misses and score of their accuracy out of 1000.
