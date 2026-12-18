# Registration is down for Advising App users

| | |
|---|---|
| From | Advising App team, Jordan Pike (team lead) |
| Severity | Sev 2 |
| Deadline | Friday, 5 PM. Add/drop closes then. |
| Scenario | `registration-down` |

## What we saw

Since about 7 AM Wednesday, registration has been down for everyone who uses the Advising App. Students can't add classes, the course list won't load, and students who open their schedule see no classes at all. A lot of them think their classes were deleted. The Help Desk has forwarded us over 200 messages this morning.

Every add the app sends to your service fails, and drops fail too. It all worked on Monday. We put out Advising App 4.2 on Tuesday night, but that release was a new look for the schedule screen and some cleanup, nothing to do with registration. Our guess is that something changed on your side overnight, or your service can't keep up with add/drop week.

## How to see it

```
./build/regservice --scenario registration-down
```

Then in a second terminal, send the same add our app sent for one student:

```
curl -X POST "http://127.0.0.1:8080/enroll?student=104233&section=30117&term=2027-SP"
```

What came back. Our app's log only keeps the status code:

```
POST /enroll 400
```

Our app shows the student: "Registration is unavailable right now. Please try again later."

## What we need from you

Fix your service today, or tell us exactly what's wrong, so students can register before add/drop closes on Friday. If you think the problem is on our side, we need proof we can show our director.
