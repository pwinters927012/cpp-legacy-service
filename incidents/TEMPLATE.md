# <Short title in the reporter's words>

| | |
|---|---|
| From | <Team or office that reported it, and who> |
| Severity | <Sev 1, Sev 2 or Sev 3> |
| Deadline | <When they need a fix> |
| Scenario | `<scenario name>` |

## What we saw

<What happened, in the reporter's own words. What they expected, what they got, when it started, and who it affects. It can include the reporter's own guess about the cause. That guess might be wrong.>

## How to see it

```
./regservice --scenario <scenario name>
```

Then in a second terminal:

```
curl -X POST "http://127.0.0.1:8080/enroll?student=<id>&section=<id>&term=<term>"
```

What came back:

```
<the response body they got>
```

## What we need from you

<What a fix looks like to the reporter, in their words.>
