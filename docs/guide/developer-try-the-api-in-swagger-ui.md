# Try the API in Swagger UI

Swagger UI shows the API contract and can call the API.

| Where | Address |
| --- | --- |
| Production | <https://icde.nl/swagger/> |
| Development | <https://dev.icde.nl/swagger/> |
| A laptop, with `npm run dev` in `web/` | <http://localhost:5173/swagger/> |

On the server, log in to ICDE first.
Swagger UI then sends your login with every call, so you do not need the button `Authorize`.

1. Click the call you want to try, such as `GET /api/opleidingen`.

   ![Swagger UI, with the call GET /api/opleidingen](images/developer-01-swagger-open.png)

2. Click `Try it out`.

   ![The button Try it out](images/developer-02-try-it-out.png)

3. Fill in the parameters, if the call has any, and click `Execute`.

   ![The button Execute](images/developer-03-execute.png)

4. Read the answer under `Response body`.

   ![The answer of the API, under Response body](images/developer-04-response.png)
