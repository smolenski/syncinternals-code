from handoff import Handoff
from one_at_a_time import OneAtATime
from readers_first import ReadersFirst
from tickets import Tickets

LOCKS = {"one": OneAtATime, "readers": ReadersFirst, "tickets": Tickets, "handoff": Handoff}
