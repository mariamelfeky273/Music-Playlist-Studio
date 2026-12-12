# Music Playlist Studio

**course:**  CS212 - Data Structure.<br>
**Project:**  51- Music plalist studio.

## **Project Details:**
a console playlist that combines four data structures into one program to have an organized dynamic music playlist <br>

## required to compile 
- C++ compiler 
- a terminal that displays UTF-8 (for the decore symbols)
## How to compile 
run the code in a c++ compiler like `VScode` or online c++ compiler
 
## **menu**
| choice | action |
|--------|--------|
| 1 | Add a track (at the start, the end, or a chosen position) |
| 2 | Remove a track by ID |
| 3 | Update a track's title and artist |
| 4 | Search a track by ID (BST) |
| 5 | Search tracks by artist (linear search) |
| 6 | Display the playlist, first to last |
| 7 | Display the playlist, last to first |
| 8 | Show tracks sorted by ID (BST inorder traversal) |
| 9 | Show the BST shape (BST preorder traversal) |
| 10 | Play the current track |
| 11 | Next track (the play-next queue is used first) |
| 12 | Previous track |
| 13 | Add a track to the play-next queue |
| 14 | Show the play-next queue |
| 15 | Show recently played (history) |
| 16 | Go back to the previously played song (history pop) |
| 17 | Show recently played and clear it |
| 18 | Exit |

## **walkthrough**
###  manual to help you navigate through the music playlist studio  <br>
- choose `1` to add a track then type the ID you want to give it then the title of the song and the artist and it will get add to the playlist , You can add any ammount of tracks you want.
- choose `2` if you want to remove a specific track , type the id of that song you want to remove , it will get deleted from the playlist , queue and history.
- choose `3` to update a track by changing its title and artist (the remains the same).
- choose `4` so you look for any track you want using its unique id
- choose `5` so you can look for all tracks a specific artist made
- choose `6` so you can display the all the tracks in the playlist by the order they were added from first to last 
- choose `7` so you can display the all the tracks in the playlist by the order they were added from last to first
- choose `8` to show tracks sortes by id (BST in order)
- choose `9` to show how the binary search tree looks like.
- choose `10` to play the current selected track / first one in the playlist 
- choose `11` to play next track queue first but if its empty or has no upcoming tracks it returns to the playlist and plays the track thats next 
- choose `12` to go back to the pervious track that was played
- choose `13` add the track you want to play next in the queue 
- choose `14` to see the queue list that upcoming to play 
- choose `15` shows the history of last 10 tracks that played with their play count number
- choose `16` like an undo button to the last played song it removes it from the history and goes back to the previous track
- choose `17` if you want to see the history and clear it 
- choose `18` if you wish to exist the program
### important notes
 - the queue takes up to only 100 tracks 
 - history only show last 10 tracks
 - the id has to be max 9 numbers  

