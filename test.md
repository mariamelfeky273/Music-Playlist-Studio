# Test Cases: Music Playlist Studio

Run the tests in order, in one session. Each test depends on the ones before it.

| # | Feature | Input (one value per line) | Expected result | Pass/Fail |
|---|---|---|---|---|
| 1 | Display empty playlist | 6 | playlist is empty. | Pass |
| 2 | Play with empty playlist | 10 | Playlist is empty. | Pass |
| 3 | Add first track | 1, 10, thriller , micheal jackson, 2 | Track added. | Pass |
| 4 | Add at end | 1, 5,poppippo, hatsune miku, 2 | Track added. | Pass |
| 5 | Add at start | 1, 20,MAMMAMIA ,maneskin, 1 | Track added. | Pass |
| 6 | Duplicate ID | 1, 10 | Duplicate ID message, nothing added | Pass |
| 7 | Invalid ID | 1, abc | Invalid ID message | Pass |
| 8 | Display forward | 6 | Order 20, 10, 5. Track 10 is CURRENT | Pass |
| 9 | Sorted by ID | 8 | Order 5, 10, 20 | Pass |
| 10 | BST shape | 9 | Root 10, left 5, right 20 | Pass |
| 11 | Search by ID | 4, 5 | Finds poppippo | Pass |
| 12 | Search missing ID | 4, 99 | Track not found | Pass |
| 13 | Search by artist | 5, maneskin | Lists track 20 | Pass |
| 14 | Play current | 10 | Plays track 10, plays: 1 | Pass |
| 15 | Next track | 11 | Plays track 5 | Pass |
| 16 | Next at the end | 11 | End of the playlist message | Pass |
| 17 | Add to queue | 13, 20 | Track ID 20 added to the queue | Pass |
| 18 | Show queue | 14 | 1 request, next up is MAMMAMIA  | Pass |
| 19 | Next from queue | 11 | Plays track 20 from the queue | Pass |
| 20 | Previous at first track | 12 | Already at the first track. | Pass |
| 21 | History | 15 | Order 20, 5, 10 | Pass |
| 22 | Back in history | 16 | Back from track 20, plays track 5, plays: 2 | Pass |
| 23 | Update track | 3, 5 | Track updated. | Pass |
| 24 | Remove track | 2, 20 | MAMMAMIA removed | Pass |
| 25 | Remove missing track | 2, 99 | Track not found | Pass |
| 26 | Display backward | 7 | Order 5 (CURRENT), 10 | Pass |
| 27 | Show and clear history | 17 | Lists 5 then 10, History cleared | Pass |
| 28 | Empty history | 15 | No songs listened to message | Pass |
| 29 | Back with no history | 16 | No earlier song message | Pass |
| 30 | Invalid menu choice | 99 | Invalid Choice message | Pass |
| 31 | Exit | 18 | Exiting... Goodbye! | Pass |
