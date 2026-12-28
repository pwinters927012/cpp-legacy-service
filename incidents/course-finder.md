# Course finder breaks when students type in the credits box

| | |
|---|---|
| From | Campus Kiosk team, Morgan Ellery (support lead) |
| Severity | Sev 3 |
| Deadline | Friday, February 12 |
| Scenario | `course-finder` |

## What we saw

Last week you added a credits filter to the course list, and we put it on the kiosks. Students pick a term, type a number of credits in a box, and see the courses that match. When they leave the box empty, we don't send credits at all.

It works most of the time. Then a student types something and the screen says "Something went wrong." They try again, get the same thing, and walk away. We counted 30 of those on Wednesday.

It mostly happens in the afternoon, when there's a line at the kiosks. Our guess is that your service gets overloaded and needs a bigger server.

## How to see it

```
./build/regservice --scenario course-finder
```

Then in a second terminal, send what one kiosk sent:

```
curl "http://127.0.0.1:8080/courses?term=2027SP&credits=four"
```

What came back:

```
{"error":"INTERNAL","message":"Something went wrong. The log has the details.","request_id":"0001"}
```

## What we need from you

- A whole number, 1 or more, keeps working the way it does now. If no course has that many credits, an empty list is fine.
- For anything else in the box, send us status 400 with the error code `BAD_CREDITS`, and a message that tells the student what to type. We'll show your message on the screen.
- When we don't send credits, keep showing every course for the term.
